#pragma once

#include <Arduino.h>

namespace app {

// -----------------------------
// OTA protocol constants
// -----------------------------

static constexpr uint32_t OTA_MAGIC = 0xDEADBEEF;

// -----------------------------
// Chunk header
// -----------------------------

#pragma pack(push, 1)

struct OtaChunkHeader {
    uint32_t magic;     // OTA_MAGIC
    uint32_t index;     // chunk index
    uint16_t size;      // data size
    uint32_t crc;       // crc32 of data
};

#pragma pack(pop)

// -----------------------------
// ACK / NACK responses
// -----------------------------

enum class OtaAckType : uint8_t {
    Ack = 1,
    Nack = 2
};

struct OtaAck {
    OtaAckType type;
    uint32_t index;
};

// -----------------------------
// Limits
// -----------------------------

static constexpr size_t OTA_MAX_CHUNK_SIZE = 1024;

} // namespace app