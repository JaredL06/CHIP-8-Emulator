#pragma once

#include <cstdint>
#include <string>

class Chip8 {
public:
    void cycle();
    bool loadROM(std::string filename);
    bool display[64][32];
    bool keypad[16];
    uint8_t delay_timer;
    uint8_t sound_timer;
    Chip8();

private:
    uint8_t memory[4096];
    uint8_t registers[16];
    uint16_t pc;
    uint16_t i;
    uint16_t stack[16];
    uint8_t sp;
    
};