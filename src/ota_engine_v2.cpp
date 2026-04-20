#include "ota_engine_v2.h"
#include "crc32.h"

namespace app {

bool OtaEngineV2::begin(size_t expectedSize) {
    expectedSize_ = expectedSize;
    receivedBytes_ = 0;
    bufferPos_ = 0;
    currentChunkIndex_ = 0;
    finished_ = false;
    failed_ = false;
    ackReady_ = false;
    return true;
}

void OtaEngineV2::reset() {
    bufferPos_ = 0;
    finished_ = false;
    failed_ = false;
    ackReady_ = false;
}

void OtaEngineV2::processBytes(const uint8_t* data, size_t len) {
    if (finished_ || failed_) return;

    for (size_t i = 0; i < len; i++) {
        if (bufferPos_ >= sizeof(buffer_)) {
            failed_ = true;
            return;
        }

        buffer_[bufferPos_++] = data[i];

        if (bufferPos_ >= sizeof(OtaChunkHeader)) {
            OtaChunkHeader* header = (OtaChunkHeader*)buffer_;

            if (header->magic != OTA_MAGIC) {
                failed_ = true;
                return;
            }

            size_t totalSize = sizeof(OtaChunkHeader) + header->size;

            if (bufferPos_ == totalSize) {
                handleChunk();
                bufferPos_ = 0;
            }
        }
    }
}

void OtaEngineV2::handleChunk() {
    OtaChunkHeader* header = (OtaChunkHeader*)buffer_;
    uint8_t* payload = buffer_ + sizeof(OtaChunkHeader);

    uint32_t crc = crc32(payload, header->size);

    if (crc != header->crc) {
        ack_.type = OtaAckType::Nack;
        ack_.index = header->index;
        ackReady_ = true;
        return;
    }

    // TODO: write to flash here

    receivedBytes_ += header->size;
    currentChunkIndex_ = header->index;

    ack_.type = OtaAckType::Ack;
    ack_.index = header->index;
    ackReady_ = true;

    if (receivedBytes_ >= expectedSize_) {
        finished_ = true;
    }
}

bool OtaEngineV2::isFinished() const {
    return finished_;
}

bool OtaEngineV2::isFailed() const {
    return failed_;
}

uint32_t OtaEngineV2::lastAckIndex() const {
    return ack_.index;
}

bool OtaEngineV2::hasAck() const {
    return ackReady_;
}

OtaAck OtaEngineV2::getAck() {
    ackReady_ = false;
    return ack_;
}

}