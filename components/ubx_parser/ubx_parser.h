#pragma once
#include <cstdint>
#include <cstddef>

enum class UbxParseResult {
    NONE,
    INCOMPLETE,
    INVALID,
    COMPLETE
};

struct UbxFrame {
    uint8_t msgClass;
    uint8_t msgId;
    const uint8_t* payload;
    uint16_t payloadLen;
};

class UbxParser {
public:
    UbxParser();
    void reset();

    // Feed one byte at a time. Returns parsing status.
    UbxParseResult feed(uint8_t byte);

    // If frame complete, get the frame.
    bool getFrame(UbxFrame& frame);

private:
    static const size_t MAX_PAYLOAD = 128;
    enum class State {
        SYNC1, SYNC2, CLASS, ID, LEN1, LEN2, PAYLOAD, CKA, CKB
    };

    State state;
    uint8_t buf[6 + MAX_PAYLOAD + 2]; // header+payload+ck
    size_t idx;
    uint16_t payloadLen;
};