#include "calculator.h"
#include <stdio.h>

calculator_t calculator_init(int32_t initial_value)
{
    calculator_t calc;
    calc.value = initial_value;
    calc.action = CALCULATOR_ACTION_SUM;
    calc.operand = 0;
    calc.active = 0; // Start with the first operand as active
    calc.state = CALCULATOR_STATE_OPERAND_ENTRY;
    calc.stage = 0;
    return calc;
}

void calculator_reset(calculator_t *calc)
{
    calc->value = 0;
    calc->operand = 0;
    calc->action = CALCULATOR_ACTION_SUM;
    calc->active = 0;
    calc->state = CALCULATOR_STATE_OPERAND_ENTRY;
    calc->stage = 0;
}

int64_t calculator_get_value(calculator_t *calc)
{
    return calc->value;
}
static void calculator_set_value(calculator_t *calc, int64_t value)
{
    calc->value = value;
}

static int64_t place_value(int8_t active)
{
    int64_t place = 1;
    for (int8_t i = 0; i < active; i++)
    {
        place *= 10;
    }
    return place;
}

static int64_t digit_at(int64_t value, int64_t place)
{
    return (int64_t)((value / place) % 10);
}

void calculator_increment(calculator_t *calc)
{
    const int64_t place = place_value(calc->active);
    if (digit_at(calc->operand, place) < 9)
    {
        calc->operand += place;
        if (calc->operand > INT32_MAX)
        {
            calc->operand = INT32_MAX; // Clamp to INT32_MAX
        }
    }
}

void calculator_decrement(calculator_t *calc)
{
    const int64_t place = place_value(calc->active);
    if (digit_at(calc->operand, place) > -9)
    {
        calc->operand -= place;
        if (calc->operand < INT32_MIN)
        {
            calc->operand = INT32_MIN; // Clamp to INT32_MIN
        }
    }
}

void calculator_reset_active(calculator_t *calc)
{
    calc->active = 0; // Reset to the first operand
}

void calculator_next_active(calculator_t *calc)
{
    calc->active = (calc->active + 1) % 9;
}

void calculator_set_action(calculator_t *calc, calculator_action_t action)
{
    calc->action = action;
}
void calculator_set_state(calculator_t *calc, calculator_enter_state_t state)
{
    calc->state = state;
}
static const char *action_to_string(calculator_action_t action)
{
    switch (action)
    {
    case CALCULATOR_ACTION_SUM:
        return "+";
    case CALCULATOR_ACTION_SUBTRACT:
        return "-";
    case CALCULATOR_ACTION_MULTIPLY:
        return "*";
    case CALCULATOR_ACTION_DIVIDE:
        return "/";
    case CALCULATOR_ACTION_RESET:
        return "RESET";
    default:
        return "UNKNOWN";
    }
}

static void print_calculator_result(calculator_t *calc, int64_t result)
{
    const char *action_str = action_to_string(calc->action);
    printf("%ld %s %ld = %ld\n", (long)calc->value, action_str, (long)calc->operand, (long)result);
}

static void calculator_calculate(calculator_t *calc, int64_t operand)
{
    const int64_t current_value = calc->value;
    int64_t result = current_value;
    switch (calc->action)
    {
    case CALCULATOR_ACTION_SUM:
        result += operand;
        break;
    case CALCULATOR_ACTION_SUBTRACT:
        result -= operand;
        break;
    case CALCULATOR_ACTION_MULTIPLY:
        result *= operand;
        break;
    case CALCULATOR_ACTION_DIVIDE:
        if (operand != 0)
        {
            result /= operand;
        }
        else
        {
            printf("Error: Division by zero\n");
        }
        break;
    default:
        break;
    }
    if (result > INT32_MAX) {
        result = INT32_MAX;
    } else if (result < INT32_MAX) {
        result = INT32_MIN;
    }
    print_calculator_result(calc, result);
    calculator_set_value(calc, result);
}

void calculator_action(calculator_t *calc)
{
    const int64_t operand = calc->operand;
    if (calc->stage == 0)
    {
        calculator_set_value(calc, operand);
    }
    else
    {
        calculator_calculate(calc, operand);
    }

    calc->operand = 0;
    calc->stage++;
}

void print_calculator_state(calculator_t *calc)
{
    const int64_t operand = calc->operand;
    const int64_t value = calc->value;
    const char *action_str = action_to_string(calc->action);
    if (calc->stage == 0)
    {
        printf("%ld\n", (long)operand);
        return;
    }
    if (calc->state == CALCULATOR_STATE_OPERAND_ENTRY)
    {
        printf("%ld %s %ld\n", (long)value, action_str, (long)operand);
    }
    else if (calc->state == CALCULATOR_STATE_ACTION_ENTRY)
    {
        printf("%ld %s\n", (long)value, action_str);
    }
}
