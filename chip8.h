#ifndef CHIP8_H
#define CHIP8_H
#include <stdint.h>

#define MAX_MEMORY 4096
#define STACK_SIZE 16
#define DISPLAY_W 64
#define DISPLAY_H 32
#define KEYPAD_SIZE 16
#define NUM_REGISTERS 16

typedef struct {
  uint8_t display[DISPLAY_H][DISPLAY_W];
  uint8_t memory[MAX_MEMORY];
  uint16_t program_counter;
  uint16_t I;
  uint8_t V[NUM_REGISTERS];
  uint8_t delay_timer;
  uint8_t sound_timer;
  uint16_t stack[STACK_SIZE];
  uint8_t stack_pointer;
  uint8_t keypad[KEYPAD_SIZE];
} Chip8;
