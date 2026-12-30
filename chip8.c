#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "chip8.h"

#define PROGRAM_START 0x200
#define SAVE_MAX 256

static const uint8_t font[80] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F}
  };

void init(Chip8 *c) {
  memset(c, 0, sizeof *c);
  c->program_counter = PROGRAM_START;
  memcpy(&c->memory[MAX_MEMORY], font, sizeof(font));
}

int load_rom(Chip8 *c, const char* file) {
  FILE *f = fopen(file, "rb");
  if (f == NULL) {
    perror("fopen");
    return 1;
  }

  if (fseek(f, 0, SEEK_END) != 0) {
    perror("fseek");
    fclose(f);
    return 1;
  }

  long f_size = ftell(f);
  if (f_size == -1) {
    perror("ftell");
    fclose(f);
    return 1;
  } 
  if (f_size == 0) {
    fprintf(stderr, "ROM is empty\n");
    fclose(f);
    return 1;
  }
  if (f_size > MAX_MEMORY - PROGRAM_START) {
    fprintf(stderr, "ROM too big: %ld bytes (max %d)\n",
            f_size, MAX_MEMORY - PROGRAM_START);
    fclose(f);
    return 1;
  }

  rewind(f);

  size_t n = fread(&c->memory[PROGRAM_START], 1, (size_t)f_size, f);
  fclose(f);

  if (n != (size_t)f_size) {
    fprintf(stderr, "read error: got %zu of %ld bytes\n", n, f_size);
    return 1;
  }
  return 0;
}

int cycle(Chip8 *c) {
  // Fetch
  if (c->program_counter > MAX_MEMORY - 2) {
    fprintf(stderr, "PC out of range: %03X\n", c->program_counter);
    return 1;
  }
  uint16_t opcode = (c->memory[c->program_counter] << 8) | c->memory[c->program_counter + 1];
  c->program_counter += 2;

  // Decode
  // Get each nibble of opcode
  uint8_t op = opcode >> 12;
  uint8_t x = (opcode >> 8) & 0xF;
  uint8_t y = (opcode >> 4) & 0xF;
  uint8_t n = opcode & 0xF;
  uint8_t nn = opcode & 0xFF;
  uint16_t nnn = opcode & 0xFFF;

  switch (op) {
  case (0x0):
    if (opcode == 0x00E0) { // clear screen
        memset(c->display, 0, sizeof(c->display));
    } else if (opcode == 0x00EE) { // returning from a subroutine
        if (c->stack_pointer == 0) {
          fprintf(stderr, "stack underflow at %03X\n", c->program_counter - 2);
          return 1;
        }
        c->stack_pointer--;
        c->program_counter = c -> stack[c->stack_pointer];
    } else {
        fprintf(stderr, "unsupported 0NNN: %04X at %03X\n", opcode, c->program_counter - 2);
    }
    break;

  case (0x1): // jump
    c->program_counter = nnn;
    break;

  case (0x2): // call subroutine
    if (c->stack_pointer >= STACK_SIZE) {
        fprintf(stderr, "stack overflow at %03X\n", c->program_counter - 2);
        return 1;
      }
    c->stack[c->stack_pointer] = c->program_counter;
    c->stack_pointer++;
    c->program_counter = nnn;
    break;
  
  case (0x3):
    if (c->V[x] == nn) {
        c->program_counter += 2;
      }
    break;

  case (0x4):
    if (c->V[x] != nn) {
        c->program_counter += 2;
      }
    break;

  case (0x5):
    if (c->V[x] == c->V[y]) {
        c->program_counter += 2;
      }
    break;

  case (0x9):
    if (c->V[x] != c->V[y]) {
        c->program_counter += 2;
      }
    break;
  
  case (0x6):
    c->V[x] = nn;
    break;

  case (0x7):
    c->V[x] += nn;
    break;

  case (0x8):
    switch (n) {
    case 0x0:
        c->V[x] = c->V[y];
        break;

    case 0x1:

    }
  }
}
