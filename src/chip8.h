#include <stdint.h>

struct chip8
{
    // simple flag to signal if the emulator is running
    uint8_t running;

    // the chip 8 has 35 opcodes which are all two bytes long
    uint16_t opcode;

    // 4K memory
    // systems memory map:
    // 0x000-0x1FF - Chip 8 interpreter (contains font set in emu)
    // 0x050-0x0A0 - Used for the built in
    // 0x200-0xFFF - Program ROM and work RAM
    //
    uint8_t memory[4096];

    // 15 8-bit general purpose registers named V0 to VE
    uint8_t V[16];

    // 16-bit register I is generally used to store memory addresses
    // PC is the program counter 
    // short = 16 bits
    uint16_t I;
    uint16_t pc;

    // graphics system: 64x32 pixels monochrome display
    uint8_t gfx[64 * 32];

    // timers registers
    uint8_t delay_timer;
    uint8_t sound_timer;

    // stack and stack pointer
    uint16_t stack[16];
    uint16_t sp;

    // hex based keypad (0x0-0xF)
    uint8_t key[16];

};
