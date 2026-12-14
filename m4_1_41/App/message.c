#include "message.h"
#include "led.h"
#include "usart.h"

static uint8_t tx_seq       = 0;   // seq of the next message we send
static uint8_t rx_expected  = 0;   // seq we expect next from the other side
static uint32_t rx_lost     = 0;   // number of lost bytes, watch it in the debugger


void send_msg(uint8_t type, bool state)
{
    uint8_t b = msg_pack(type, state, tx_seq);
    HAL_UART_Transmit(&huart1, &b, 1, 10);
    tx_seq = (tx_seq + 1) & MSG_SEQ_MASK;   // 0..15, then wraps to 0
}

void handle_msg(uint8_t b, struct led_s *led)
{
    uint8_t seq = MSG_SEQ(b);

    if (MSG_TYPE(b) == MSG_HELLO) {
        // The other side has just booted: resync, don't count a loss
    } else if (seq != rx_expected) {
        rx_lost++;
    }
    rx_expected = (seq + 1) & MSG_SEQ_MASK;

    switch (MSG_TYPE(b)) {
    case MSG_BUTTON:
        led_set(led, MSG_STATE(b));
        break;
    case MSG_HELLO:
    case MSG_PING:
    default:
        break;
    }
}