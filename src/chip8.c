#include <stdio.h>
#include <SDL2/SDL.h>
#include "chip8.h"

void decodeAndExecuteOpcode(chip8* system, uint16_t opcode) {
    switch (opcode & 0xF000) {
    case 0x0000:
        // 
        break;
    case 0x1000:
        // Jump to address NNN
        break;

    case 0x2000:
        // Call subroutine at NNN
        break;

    case 0x3000:
        // Skip next instruction if VX equals NN
        break;

    case 0x4000:
        // Skip next instruction if VX doesn't equal NN
        break;

    case 0x5000:
        // Skip next instruction if VX equals VY
        break;

    case 0x6000:
        // Set VX to NN
        break;

    case 0x7000:
        // Add NN to VX (carry flag is not changed)
        break;

    case 0x8000:
        switch (opcode & 0x000F) {
        case 0x0000:
            // Set VX to the value of VY
            break;
        case 0x0001:
            // Set VX to VX OR VY
            break;
        case 0x0002:
            // Set VX to VX AND VY
            break;
        case 0x0003:
            // Set VX to VX XOR VY
            break;
        case 0x0004:
            // Add VY to VX. Set VF to 1 if there's a carry, else 0
            break;
        case 0x0005:
            // Subtract VY from VX. Set VF to 0 if there's a borrow, else 1
            break;
        case 0x0006:
            // Store least significant bit of VX in VF, then shift VX right by 1
            break;
        case 0x0007:
            // Set VX to VY minus VX. Set VF to 0 if there's a borrow, else 1
            break;
        case 0x000E:
            // Store most significant bit of VX in VF, then shift VX left by 1
            break;
        default:
            // Unknown opcode
            break;
        }
        break;

    case 0x9000:
        // Skip next instruction if VX doesn't equal VY
        break;

    case 0xA000:
        // Set I to address NNN
        break;

    case 0xB000:
        // Jump to address NNN plus V0
        break;

    case 0xC000:
        // Set VX to a random number AND NN
        break;


    case 0xD000:
        // Draw a sprite at coordinate (VX, VY) with width 8 pixels and height N pixels
        break;

    case 0xE000:
        // Key operations
        switch (opcode & 0x00FF) {

        case 0x009E:
            // Skip next instruction if key stored in VX is pressed
            break;

        case 0x00A1:
            // Skip next instruction if key stored in VX is not pressed
            break;

        default:
            break;
        }
        break;

    case 0xF000:
        switch (opcode & 0x00FF) {
        case 0x0007:
            // Set VX to the value of the delay timer
            break;
        case 0x000A:
            // Wait for a key press and store the value of the key in VX
            break;
        case 0x0015:
            // Set the delay timer to VX
            break;
        case 0x0018:
            // Set the sound timer to VX
            break;
        case 0x001E:
            // Add VX to I
            break;
        case 0x0029:
            // Set I to the location of the sprite for the character in VX
            break;
        case 0x0033:
            // Store the binary-coded decimal representation of VX in memory locations I, I+1, and I+2
            break;
        case 0x0055:
            // Store registers V0 to VX in memory starting at location I
            break;
        case 0x0065:
            // Read registers V0 to VX from memory starting at location I
            break;
        default:
            break;
        }
        break;

    default:
        // Unknown opcode
        break;
    }


}

void emulateCycle(chip8* system) {
    // Fetch opcode
    system->opcode = (system->memory[system->pc] << 8) | system->memory[system->pc + 1];
    system->pc += 2;

    // Decode and execute opcode
    decodeAndExecuteOpcode(system, system->opcode);

}

void initialize(chip8* system) {
    system->pc = 0x200; // Program counter starts at 0x200
    system->opcode = 0; // Reset current opcode
    system->I = 0;      // Reset index register
    system->sp = 0;     // Reset stack pointer

    // Clear display
    for(int i = 0; i < 64 * 32; ++i) {
        system->gfx[i] = 0;
    }

    // Clear stack, registers, and memory
    for(int i = 0; i < 16; ++i) {
        system->stack[i] = 0;
        system->V[i] = 0;
        system->key[i] = 0;
    }
    for(int i = 0; i < 4096; ++i) {
        system->memory[i] = 0;
    }

    // Load fontset
    uint8_t chip8_fontset[80] = {
        // Font data here
    };
    for(int i = 0; i < 80; ++i) {
        system->memory[i] = chip8_fontset[i];
    }

    // Reset timers
    system->delay_timer = 0;
    system->sound_timer = 0;

    system->running = 1; // Set running flag
}