#pragma once

#include <stdint.h>

typedef enum
{
    CALCULATOR_ACTION_SUM,
    CALCULATOR_ACTION_SUBTRACT,
    CALCULATOR_ACTION_MULTIPLY,
    CALCULATOR_ACTION_DIVIDE,
    CALCULATOR_ACTION_RESET,
    CALCULATOR_ACTION_LENGTH
} calculator_action_t;

typedef enum
{
    CALCULATOR_STATE_OPERAND_ENTRY,
    CALCULATOR_STATE_ACTION_ENTRY,
} calculator_enter_state_t;

typedef struct
{
    int64_t value;
    int64_t operand;
    calculator_action_t action;
    int8_t active;
    calculator_enter_state_t state;
    uint32_t stage;
} calculator_t;

calculator_t calculator_init(int32_t initial_value);

int64_t calculator_get_value(calculator_t *calc);
void calculator_reset(calculator_t *calc);
void calculator_increment(calculator_t *calc);
void calculator_decrement(calculator_t *calc);
void calculator_reset_active(calculator_t *calc);
void calculator_next_active(calculator_t *calc);
void calculator_set_state(calculator_t *calc, calculator_enter_state_t state);
void calculator_set_action(calculator_t *calc, calculator_action_t action);
void calculator_action(calculator_t *calc);

void print_calculator_state(calculator_t *calc);
