#pragma once
enum { I2S_MODE_STD, I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_MONO, I2S_STD_SLOT_LEFT, I2S_RX_TRANSFORM_32_TO_16 };
struct I2SClass { void setPins(int, int, int, int) {} void setTimeout(int) {} template <class... A> bool begin(A...) { return true; } template <class... A> bool configureRX(A...) { return true; } };
