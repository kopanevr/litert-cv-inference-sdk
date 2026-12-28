from litert_quantizer import quantizer, recipe

qt = quantizer.Quantizer("../models/selfie_multiclass_256x256.tflite")
qt.load_quantization_recipe(recipe.dynamic_wi8_afp32)