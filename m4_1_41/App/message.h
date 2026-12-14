#pragma once

#include <stdint.h>
#include <stdbool.h>

struct led_s;

#define MSG_STATE_BIT   (1u << 7)
#define MSG_TYPE_SHIFT  4
#define MSG_TYPE_MASK   (0x7u << MSG_TYPE_SHIFT)
#define MSG_SEQ_MASK    0x0Fu

enum { MSG_BUTTON = 0, MSG_HELLO = 1, MSG_PING = 2 };

static inline uint8_t msg_pack(uint8_t type, bool state, uint8_t seq) {
  return (state ? MSG_STATE_BIT : 0)
       | ((type << MSG_TYPE_SHIFT) & MSG_TYPE_MASK)
       | (seq & MSG_SEQ_MASK);
}

#define MSG_STATE(b) (((b) & MSG_STATE_BIT) != 0)
#define MSG_TYPE(b)  (((b) & MSG_TYPE_MASK) >> MSG_TYPE_SHIFT)
#define MSG_SEQ(b)   ((b) & MSG_SEQ_MASK)

void send_msg(uint8_t type, bool state);
void handle_msg(uint8_t msg, struct led_s *led);