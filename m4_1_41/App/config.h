#pragma once

#include "main.h"   

#if defined(STM32F411xE)

// Define Transmit (TX) and Receive (RX) pins for USART1
#define TX_PORT GPIOA
#define TX_PIN GPIO_PIN_9

#define RX_PORT GPIOA
#define RX_PIN GPIO_PIN_10

// led pin
#define LED_PORT GPIOC
#define LED_PIN 13
#define LED_ACTIVE_HIGH false

// Key button pin
#define BUTTON_PORT GPIOA
#define BUTTON_PIN 0
#define BUTTON_ACTIVE_HIGH false

#elif defined(STM32H750xx)

// Define Transmit (TX) and Receive (RX) pins for USART1
#define TX_PORT GPIOB
#define TX_PIN GPIO_PIN_14

#define RX_PORT GPIOB
#define RX_PIN GPIO_PIN_15

// led pin
#define LED_PORT GPIOE
#define LED_PIN 3
#define LED_ACTIVE_HIGH true

// Key button pin
#define BUTTON_PORT GPIOC
#define BUTTON_PIN 13
#define BUTTON_ACTIVE_HIGH true

#else
#error "Unknown MCU"
#endif