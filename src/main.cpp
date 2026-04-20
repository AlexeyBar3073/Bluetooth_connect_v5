#include <Arduino.h>
#include "ota_engine_v2.h"
#include "crc32.h"

using namespace app;

OtaEngineV2 ota;

bool testStarted = false;

void sendTestChunk(uint32_t index, const uint8_t* data, uint16_t size) {
    uint8_t buffer[sizeof(OtaChunkHeader) + OTA_MAX_CHUNK_SIZE];

    OtaChunkHeader header;
    header.magic = OTA_MAGIC;
    header.index = index;
    header.size = size;
    header.crc = crc32(data, size);

    memcpy(buffer, &header, sizeof(header));
    memcpy(buffer + sizeof(header), data, size);

    ota.processBytes(buffer, sizeof(header) + size);
}

void setup() {
    Serial.begin(115200);
    delay(2000);
    Serial.println("OTA TEST READY");
}

void loop() {
    static bool started = false;
    static uint32_t nextChunk = 0;

    static uint8_t data1[5] = {1,2,3,4,5};
    static uint8_t data2[5] = {6,7,8,9,10};

    if (!started) {
        started = true;

        Serial.println("START TEST");

        ota.begin(10);

        // отправляем только первый чанк
        sendTestChunk(0, data1, 5);
        nextChunk = 1;
    }

    if (ota.hasAck()) {
        OtaAck ack = ota.getAck();

        if (ack.type == OtaAckType::Ack) {
            Serial.print("ACK ");
            Serial.println(ack.index);

            // отправляем следующий только после ACK
            if (nextChunk == 1) {
                sendTestChunk(1, data2, 5);
                nextChunk = 2;
            }
        } else {
            Serial.print("NACK ");
            Serial.println(ack.index);

            // resend
            if (ack.index == 0) {
                sendTestChunk(0, data1, 5);
            } else if (ack.index == 1) {
                sendTestChunk(1, data2, 5);
            }
        }
    }

    if (ota.isFinished()) {
        Serial.println("OTA FINISHED");
        while (true) delay(1000);
    }

    if (ota.isFailed()) {
        Serial.println("OTA FAILED");
        while (true) delay(1000);
    }
}