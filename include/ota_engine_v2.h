#pragma once

#include <Arduino.h>
#include "ota_protocol.h"

namespace app {

class OtaEngineV2 {
public:
    bool begin(size_t expectedSize);
    void reset();

    // feed raw bytes from transport
    void processBytes(const uint8_t* data, size_t len);

    bool isFinished() const;
    bool isFailed() const;

    uint32_t lastAckIndex() const;
    bool hasAck() const;
    OtaAck getAck();

private:
    void handleChunk();

    uint8_t buffer_[OTA_MAX_CHUNK_SIZE + sizeof(OtaChunkHeader)];
    size_t bufferPos_ = 0;

    uint32_t expectedSize_ = 0;
    uint32_t receivedBytes_ = 0;
    uint32_t currentChunkIndex_ = 0;

    bool finished_ = false;
    bool failed_ = false;

    bool ackReady_ = false;
    OtaAck ack_;
};

}