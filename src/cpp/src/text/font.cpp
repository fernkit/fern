#include "../../include/fern/text/font.hpp"
#include "../../include/fern/core/canvas.hpp"
#include "font_data.hpp"
#include <cstring>

namespace Fern {
    namespace DrawText {
        // Position of a character in SIMPLE_FONT, or -1 if the font does not have it
        static int getCharIndex(char c) {
            int char_index = -1;
            
            if (c >= 'A' && c <= 'Z') {
                char_index = c - 'A';  // 0-25 (A-Z)
            } else if (c >= '0' && c <= '9') {
                char_index = 26 + (c - '0');  // 26-35 (0-9)
            } else if (c >= 'a' && c <= 'z') {
                char_index = 36 + (c - 'a');  // 36-61 (a-z)
            } else {
                // Handle special symbols
                switch (c) {
                    case '+': char_index = 62; break;  // +
                    case '-': char_index = 63; break;  // -
                    case '*': char_index = 64; break;  // × (multiply) - map * to ×
                    case '/': char_index = 65; break;  // ÷ (divide) - map / to ÷
                    case '=': char_index = 66; break;  // =
                    case '(': char_index = 67; break;  // (
                    case ')': char_index = 68; break;  // )
                    case '.': char_index = 69; break;  // .
                    case '!': char_index = 70; break;  // !
                    case ',': char_index = 71; break;  // ,
                    case ':': char_index = 72; break;  // :
                    case '%': char_index = 73; break;  // %
                    case '?': char_index = 74; break;  // ?
                    case '\'': char_index = 75; break; // '
                    default: break; // Unsupported character
                }
            }
            
            return char_index;
        }
        
        int getCharWidth(char c, int scale) {
            return (getCharIndex(c) == -1 ? 4 : 8) * scale;
        }
        
        void drawChar(char c, int x, int y, int scale, uint32_t color) {
            if (!globalCanvas) return;
            
            int char_index = getCharIndex(c);
            if (char_index == -1) return;
            
            for (int row = 0; row < 8; row++) {
                unsigned char row_bits = FontData::SIMPLE_FONT[char_index][row];
                
                for (int col = 0; col < 8; col++) {
                    if (row_bits & (1 << (7 - col))) {
                        int base_x = x + col * scale;
                        int base_y = y + row * scale;
                        
                        for (int sy = 0; sy < scale; sy++) {
                            for (int sx = 0; sx < scale; sx++) {
                                int px = base_x + sx;
                                int py = base_y + sy;
                                
                                if (px >= 0 && px < globalCanvas->getWidth() && 
                                    py >= 0 && py < globalCanvas->getHeight()) {
                                    globalCanvas->getBuffer()[py * globalCanvas->getWidth() + px] = color;
                                }
                            }
                        }
                    }
                }
            }
        }
        
        void drawText(const char* text, int x, int y, int scale, uint32_t color) {
            int cursor_x = x;
            for (const char* p = text; *p != '\0'; p++) {
                if ((unsigned char)*p == 0xC3 && p[1] != '\0') {
                    // Handle UTF-8 encoded symbols
                    unsigned char second = (unsigned char)p[1];
                    if (second == 0x97) { // ×
                        drawChar('*', cursor_x, y, scale, color); // Use * mapping
                        cursor_x += 8 * scale;
                        p++; // Skip the second byte
                    } else if (second == 0xB7) { // ÷  
                        drawChar('/', cursor_x, y, scale, color); // Use / mapping
                        cursor_x += 8 * scale;
                        p++; // Skip the second byte
                    } else {
                        cursor_x += 4 * scale; // Unknown UTF-8 sequence
                        p++; // Skip the second byte
                    }
                } else {
                    // Spaces and unsupported characters draw nothing and only add space
                    drawChar(*p, cursor_x, y, scale, color);
                    cursor_x += getCharWidth(*p, scale);
                }
            }
        }
    }
}