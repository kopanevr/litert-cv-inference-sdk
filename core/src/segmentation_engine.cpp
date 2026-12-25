#include "vision_core/segmentation_engine.hpp"

#include <vector>

#include "litert/cc/litert_common.h"
#include "litert/cc/litert_compiled_model.h"
#include "litert/cc/litert_environment.h"
#include "litert/cc/litert_macros.h"
#include "litert/cc/litert_options.h"
#include "litert/cc/litert_tensor_buffer.h"
#include "pipeline/postprocessor.hpp"
#include "pipeline/preprocessor.hpp"

namespace vision::core {

struct SegmentationEngine::Impl {
  litert::Environment env;
  litert::CompiledModel compiled_model;
  std::vector<litert::TensorBuffer> input_buffers;
  std::vector<litert::TensorBuffer> output_buffers;

  //
  static litert::Expected<std::unique_ptr<Impl>> Create(
      const std::string& model_path) {
    LITERT_ASSIGN_OR_RETURN(auto env, litert::Environment::Create({}));

    LITERT_ASSIGN_OR_RETURN(auto options, litert::Options::Create());
    options.SetHardwareAccelerators(litert::HwAccelerators::kCpu);

    LITERT_ASSIGN_OR_RETURN(
        auto model, litert::CompiledModel::Create(env, model_path, options));

    LITERT_ASSIGN_OR_RETURN(auto inputs, model.CreateInputBuffers());
    LITERT_ASSIGN_OR_RETURN(auto outputs, model.CreateOutputBuffers());

    return std::unique_ptr<Impl>(new Impl{std::move(env), std::move(model),
                                          std::move(inputs),
                                          std::move(outputs)});
  }

  //
  litert::Expected<void> RunPipeline(const ImageView& input,
                                     SegmentationMask& output) {
    if (!input.data || input.width <= 0 || input.height <= 0) {
      return litert::Unexpected(litert::Status::kErrorInvalidArgument);
    }
    if (input_buffers.empty() || output_buffers.empty()) {
      return litert::Unexpected(litert::Status::kErrorRuntimeFailure);
    }

    // 1.
    {
      LITERT_ASSIGN_OR_RETURN(
          auto in_lock,
          litert::TensorBufferScopedLock::Create<float>(
              input_buffers[0], litert::TensorBuffer::LockMode::kWrite));

      TensorView<float> input_view{
          .data = in_lock.second, .height = 0, .width = 0, .channels = 0};

      if (!pipeline::Preprocess(input, input_view)) {
        return litert::Unexpected(litert::Status::kErrorRuntimeFailure);
      }
    }

    // 2.
    LITERT_RETURN_IF_ERROR(compiled_model.Run(input_buffers, output_buffers));

    LITERT_ASSIGN_OR_RETURN(const auto out_type,
                            output_buffers[0].TensorType());
    const auto& dims = out_type.Layout().Dimensions();

    std::vector<SegmentationMask> masks;

    // 3.
    {
      LITERT_ASSIGN_OR_RETURN(
          auto out_lock,
          litert::TensorBufferScopedLock::Create<float>(
              output_buffers[0], litert::TensorBuffer::LockMode::kRead));

      //
      TensorView<const float> output_view{.data = out_lock.second,
                                          .height = dims[1],
                                          .width = dims[2],
                                          .channels = dims[3]};

      if (!pipeline::Postprocess(output_view, masks)) {
        return litert::Unexpected(litert::Status::kErrorRuntimeFailure);
      }
    }

    return {};
  }
};

//
SegmentationEngine::SegmentationEngine(std::unique_ptr<Impl> impl)
    : impl_(std::move(impl)) {}

//
std::unique_ptr<SegmentationEngine> SegmentationEngine::Create(
    const std::string& model_path) {
  auto impl_res = Impl::Create(model_path);
  if (!impl_res) {
    return nullptr;
  }

  return std::unique_ptr<SegmentationEngine>(
      new SegmentationEngine(std::move(*impl_res)));
}

//
bool SegmentationEngine::Process(const ImageView& input,
                                 SegmentationMask& output) {
  auto res = impl_->RunPipeline(input, output);
  if (!res) {
    return false;
  }
  return true;
}

SegmentationEngine::~SegmentationEngine() = default;
SegmentationEngine::SegmentationEngine(SegmentationEngine&&) = default;
SegmentationEngine& SegmentationEngine::operator=(SegmentationEngine&&) =
    default;

}  // namespace vision::core
