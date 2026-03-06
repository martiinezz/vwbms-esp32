#ifndef CAN_COMPATIBILITY_H
#define CAN_COMPATIBILITY_H

#include <esp32_can.h>

// Undefine macros that might conflict with our wrapper
#ifdef Can0
#undef Can0
#endif
#ifdef Can1
#undef Can1
#endif

struct CAN_message_t {
  uint32_t id;          // can identifier
  uint8_t ext;          // identifier is extended
  uint8_t len;          // length of data
  uint16_t timeout;     // milliseconds, used on transmit
  uint8_t buf[8];
};

struct CAN_filter_t {
    struct {
        uint8_t extended;
    } flags;
};

class ESP32_FlexCAN {
public:
    ESP32_FlexCAN(CAN_COMMON &bus) : _bus(bus) {}
    void begin(uint32_t baud) { _bus.begin(baud); }
    int available() { return _bus.available(); }
    int read(CAN_message_t &msg) {
        CAN_FRAME frame;
        if (_bus.readFrame(frame)) {
            msg.id = frame.id;
            msg.ext = frame.extended;
            msg.len = frame.length;
            for (int i=0; i<8; i++) msg.buf[i] = frame.data.bytes[i];
            return 1;
        }
        return 0;
    }
    int write(const CAN_message_t &msg) {
        CAN_FRAME frame;
        frame.id = msg.id;
        frame.extended = msg.ext;
        frame.length = msg.len;
        for (int i=0; i<8; i++) frame.data.bytes[i] = msg.buf[i];
        return _bus.sendFrame(frame);
    }
    void setFilter(CAN_filter_t &filter, int mailbox) {
        // Simple implementation
    }
private:
    CAN_COMMON &_bus;
};

extern ESP32_FlexCAN Can0;

#endif
