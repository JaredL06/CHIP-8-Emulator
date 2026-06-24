#include "chip8.h"
#include <fstream>
#include <iostream>
#include <cstdlib>

bool Chip8::loadROM(std::string filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()){
        std::cout << "File could not be opened." << std::endl;
        return false;
    }
    file.seekg(0, std::ios::end);
    int fileSize = file.tellg();
    if (fileSize > 3584){
        std::cout << "File size is too large." << std::endl;
        return false;
    }
    file.seekg(0, std::ios::beg);
    file.read(reinterpret_cast<char*>(&memory[512]), fileSize);
    return true;

}

Chip8::Chip8(){
    for (int pointer = 0; pointer < sizeof(registers)/sizeof(uint8_t); pointer++){
        registers[pointer] = 0;
    }
    pc = 0x200;
    delay_timer = 0;
    sound_timer = 0;
    sp = 0; 
    i = 0;
    uint8_t fontset[80] = {
        0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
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
        0xF0, 0x80, 0xF0, 0x80, 0x80  // F
        };
    for (int pointer = 0; pointer < sizeof(fontset)/sizeof(uint8_t); pointer++){
        memory[pointer] = fontset[pointer];
    }

    for (int pointer = 0; pointer < sizeof(stack)/sizeof(uint16_t); pointer++){
        stack[pointer] = 0;
    }
    for (int pointer = 0; pointer < sizeof(keypad)/sizeof(bool); pointer++){
        keypad[pointer] = false;
    }
    for (int pointer1 = 0; pointer1 < sizeof(display)/sizeof(display[0]); pointer1++){
        for (int pointer2 = 0; pointer2 < sizeof(display[0])/sizeof(bool); pointer2++){
            display[pointer1][pointer2] = false;
        }
    }
}

void Chip8::cycle() {
    uint16_t opcode = (memory[pc] << 8) | memory[pc+1];

    pc += 2;

    switch (opcode >> 12){
        case 0x0:
            switch (opcode & 0x00FF){
                case 0xE0:
                   for (int pointer1 = 0; pointer1 < sizeof(display)/sizeof(display[0]); pointer1++){
                        for (int pointer2 = 0; pointer2 < sizeof(display[0])/sizeof(bool); pointer2++){
                            display[pointer1][pointer2] = false;
                        }
                    }
                    break;
                case 0xEE:
                    sp--;
                    pc = stack[sp];
                    break;
            }
            break;
        case 0x1:
            pc = (opcode & 0x0FFF);
            break;
        case 0x2:
            stack[sp] = pc;
            sp++;
            pc = (opcode & 0x0FFF);
            break;
        case 0x3:
            if (registers[(opcode >> 8) & 0x0F] == (opcode & 0x00FF)){
                pc += 2;
            }
            break;
        case 0x4:
            if (registers[(opcode >> 8) & 0x0F] != (opcode & 0x00FF)){
                pc += 2;
            }
            break;
        case 0x5:
            if (registers[(opcode >> 8) & 0x0F] == registers[(opcode >> 4) & 0x00F]){
                pc += 2;
            }
            break;
        case 0x6:
            registers[(opcode >> 8) & 0x0F] = opcode & 0x00FF;
            break;
        case 0x7:
            registers[(opcode >> 8) & 0x0F] += opcode & 0x00FF;
            break;
        case 0x8:
            switch (opcode & 0x000F){
                case 0x0:
                    registers[(opcode >> 8) & 0x0F] = registers[(opcode >> 4) & 0x00F];
                    break;
                case 0x1:
                    registers[(opcode >> 8) & 0x0F] = registers[(opcode >> 8) & 0x0F] | registers[(opcode >> 4) & 0x00F];
                    break;
                case 0x2:
                    registers[(opcode >> 8) & 0x0F] = registers[(opcode >> 8) & 0x0F] & registers[(opcode >> 4) & 0x00F];
                    break;
                case 0x3:
                    registers[(opcode >> 8) & 0x0F] = registers[(opcode >> 8) & 0x0F] ^ registers[(opcode >> 4) & 0x00F];
                    break;
                case 0x4:{
                    uint8_t x = (opcode >> 8) & 0x0F;
                    uint8_t y = (opcode >> 4) & 0x00F;
                    if (registers[x] + registers[y] > 255){
                        registers[15] = 1;  
                    }
                    else{
                        registers[15] = 0;
                    }
                    registers[x] = registers[x] + registers[y];
                    break;
                }
                case 0x5:{
                    uint8_t x = (opcode >> 8) & 0x0F;
                    uint8_t y = (opcode >> 4) & 0x0F;
                    if (registers[x] >= registers[y]){
                        registers[0xF] = 1;
                    }
                    else{
                        registers[0xF] = 0;
                    }
                    registers[x] = registers[x] - registers[y];
                    break;
                }
                case 0x6:{
                    uint8_t x = (opcode >> 8) & 0x0F;
                    registers[0xF] = registers[x] & 0x1;
                    registers[x] >>= 1;
                    break;
                }
                case 0x7:{
                    uint8_t x = (opcode >> 8) & 0x0F;
                    uint8_t y = (opcode >> 4) & 0x0F;
                    registers[0xF] = registers[y] >= registers[x] ? 1 : 0;
                    registers[x] = registers[y] - registers[x];
                    break;
                }
                case 0xE:{
                    uint8_t x = (opcode >> 8) & 0x0F;
                    registers[0xF] = (registers[x] >> 7) & 0x1;
                    registers[x] <<= 1;
                    break;
                }
            }
            break;
        case 0x9:{
            uint8_t x = (opcode >> 8) & 0x0F;
            uint8_t y = (opcode >> 4) & 0x0F;
            if (registers[x] != registers[y]){
                pc += 2;
            }
            break;
        }
        case 0xA:
            i = opcode & 0x0FFF;
            break;
        case 0xB:
            pc = (opcode & 0x0FFF) + registers[0];
            break;
        case 0xC:{
            uint8_t x = (opcode >> 8) & 0x0F;
            uint8_t nn = opcode & 0x00FF;
            registers[x] = (rand() % 256) & nn;
            break;
        }
        case 0xD:{
            uint8_t x = registers[(opcode >> 8) & 0x0F] % 64;
            uint8_t y = registers[(opcode >> 4) & 0x0F] % 32;
            uint8_t height = opcode & 0x000F;
            registers[0xF] = 0;

            for (int row = 0; row < height; row++){
                uint8_t spriteByte = memory[i + row];
                for (int col = 0; col < 8; col++){
                    bool spritePixel = (spriteByte >> (7 - col)) & 0x1;
                    if (spritePixel){
                        int px = (x + col) % 64;
                        int py = (y + row) % 32;
                        if (display[px][py]){
                            registers[0xF] = 1;
                        }
                        display[px][py] ^= true;
                    }
                }
            }
            break;
        }
        case 0xE:{
            uint8_t x = (opcode >> 8) & 0x0F;
            switch (opcode & 0x00FF){
                case 0x9E:
                    if (keypad[registers[x]]){
                        pc += 2;
                    }
                    break;
                case 0xA1:
                    if (!keypad[registers[x]]){
                        pc += 2;
                    }
                    break;
            }
            break;
        }
        case 0xF:{
            uint8_t x = (opcode >> 8) & 0x0F;
            switch (opcode & 0x00FF){
                case 0x07:
                    registers[x] = delay_timer;
                    break;
                case 0x0A:{
                    bool keyPressed = false;
                    for (int k = 0; k < 16; k++){
                        if (keypad[k]){
                            registers[x] = k;
                            keyPressed = true;
                            break;
                        }
                    }
                    if (!keyPressed){
                        pc -= 2;
                    }
                    break;
                }
                case 0x15:
                    delay_timer = registers[x];
                    break;
                case 0x18:
                    sound_timer = registers[x];
                    break;
                case 0x1E:
                    i += registers[x];
                    break;
                case 0x29:
                    i = registers[x] * 5;
                    break;
                case 0x33:
                    memory[i]     = registers[x] / 100;
                    memory[i + 1] = (registers[x] / 10) % 10;
                    memory[i + 2] = registers[x] % 10;
                    break;
                case 0x55:
                    for (int k = 0; k <= x; k++){
                        memory[i + k] = registers[k];
                    }
                    break;
                case 0x65:
                    for (int k = 0; k <= x; k++){
                        registers[k] = memory[i + k];
                    }
                    break;
            }
            break;
        }
    }

}