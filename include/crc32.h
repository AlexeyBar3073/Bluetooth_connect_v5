#pragma once

#include <Arduino.h>

namespace app {

uint32_t crc32(const uint8_t* data, size_t length);

}