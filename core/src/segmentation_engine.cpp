#include "vision_core/segmentation_engine.hpp"

#include "litert/cc/litert_common.h"
#include "litert/cc/litert_compiled_model.h"
#include "litert/cc/litert_environment.h"

namespace vision::core {

struct Impl {
    litert::Environment env;
    litert::CompiledModel compiled_model;

    static litert::Expected<Impl> InitEnvironment() {
      LITERT_ASSIGN_OR_RETURN(auto env, litert::Environment::Create({}));

      LITERT_ASSIGN_OR_RETURN(auto options, litert::Options::Create());
      options.SetHardwareAccelerators(litert::HwAccelerators::kCpu);

      LITERT_ASSIGN_OR_RETURN(auto model, litert::CompiledModel::Create(env, model_path, options));

      return Impl{std::move(env), std::move(model)};
    }
};

SegmentationEngine::SegmentationEngine(const std::string& model_path)
    : impl_(std::make_unique<Impl>(model_path)) {}

SegmentationEngine::~SegmentationEngine() = default;

}  // namespace vision::core
