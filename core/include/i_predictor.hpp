#pragma once

//

#include <vector>

//

#include "inference_types.hpp"

//

namespace inference {
/// @brief
template <typename InputT, typename OutputT>
class IPredictor {
 public:
  virtual ~IPredictor() = default;

  /// @brief Выполняет предсказание на основе входных данных.
  /// @param input Входные данные.
  /// @return OutputT Результат работы модели.
  [[nodiscard]] virtual OutputT predict(const InputT &input) = 0;
};
}  // namespace inference
