#include "ubx_parser.h"
#include <cstring>

#define UBX_SYNC_CHAR1 0xB5
#define UBX_SYNC_CHAR2 0x62

UbxParser::UbxParser() {
    reset();
}

void UbxParser::reset() {
    state = State::SYNC1;
    idx = 0;
    payloadLen = 0;
}

UbxParseResult UbxParser::feed(uint8_t byte) {
    switch (state) {
        case State::SYNC1:
            if (byte == UBX_SYNC_CHAR1) {
                buf[0] = byte;
                idx = 1;
                state = State::SYNC2;
            }
            break;
        case State::SYNC2:
            if (byte == UBX_SYNC_CHAR2) {
                buf[idx++] = byte;
                state = State::CLASS;
            } else {
                state = State::SYNC1;
            }
            break;
        case State::CLASS:
            buf[idx++] = byte;
            state = State::ID;
            break;
        case State::ID:
            buf[idx++] = byte;
            state = State::LEN1;
            break;
        case State::LEN1:
            buf[idx++] = byte;
            payloadLen = byte;
            state = State::LEN2;
            break;
        case State::LEN2:
            buf[idx++] = byte;
            payloadLen |= (byte << 8);
            if (payloadLen > MAX_PAYLOAD) {
                state = State::SYNC1;
                return UbxParseResult::INVALID;
            }
            if (payloadLen == 0) {
                state = State::CKA;
            } else {
                state = State::PAYLOAD;
            }
            break;
        case State::PAYLOAD:
            buf[idx++] = byte;
            if (idx == 6 + payloadLen) {
                state = State::CKA;
            }
            break;
        case State::CKA:
            buf[idx++] = byte;
            state = State::CKB;
            break;
        case State::CKB:
            buf[idx++] = byte;
            // Check checksum
            uint8_t ckA = 0, ckB = 0;
            for (size_t i = 2; i < 6 + payloadLen; ++i) {
                ckA = ckA + buf[i];
                ckB = ckB + ckA;
            }
            if (ckA == buf[6 + payloadLen] && ckB == buf[6 + payloadLen + 1]) {
                state = State::SYNC1;
                return UbxParseResult::COMPLETE;
            } else {
                state = State::SYNC1;
                return UbxParseResult::INVALID;
            }
            break;
    }
    return UbxParseResult::INCOMPLETE;
}

bool UbxParser::getFrame(UbxFrame& frame) {
    if (idx < 8) return false;
    frame.msgClass = buf[2];
    frame.msgId = buf[3];
    frame.payloadLen = payloadLen;
    frame.payload = &buf[6];
    return true;
}