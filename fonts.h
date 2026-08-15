#ifndef X5H_FONT_H
#define X5H_FONT_H

#include <Arduino.h>
#include <cstring>

// ============================================================
// X5H 8x8 Font - Latin + Azerbaycan Özel Karakterleri
// ============================================================

inline void x5hGetFontGlyph(char c, uint8_t glyph[8]) {
  memset(glyph, 0, 8);
  switch (c) {
    // ---- Rakamlar ----
    case '0':
      {
        static const uint8_t g[] = { 0x3C, 0x66, 0x6E, 0x76, 0x66, 0x66, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case '1':
      {
        static const uint8_t g[] = { 0x18, 0x38, 0x18, 0x18, 0x18, 0x18, 0x7E, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case '2':
      {
        static const uint8_t g[] = { 0x3C, 0x66, 0x0C, 0x18, 0x30, 0x60, 0x7E, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case '3':
      {
        static const uint8_t g[] = { 0x3C, 0x66, 0x06, 0x1C, 0x06, 0x66, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case '4':
      {
        static const uint8_t g[] = { 0x0C, 0x1C, 0x3C, 0x6C, 0x7E, 0x0C, 0x0C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case '5':
      {
        static const uint8_t g[] = { 0x7E, 0x60, 0x7C, 0x06, 0x06, 0x66, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case '6':
      {
        static const uint8_t g[] = { 0x1C, 0x30, 0x60, 0x7C, 0x66, 0x66, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case '7':
      {
        static const uint8_t g[] = { 0x7E, 0x06, 0x0C, 0x18, 0x30, 0x30, 0x30, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case '8':
      {
        static const uint8_t g[] = { 0x3C, 0x66, 0x66, 0x3C, 0x66, 0x66, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case '9':
      {
        static const uint8_t g[] = { 0x3C, 0x66, 0x66, 0x3E, 0x06, 0x0C, 0x38, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }

    // ---- Büyük harfler ----
    case 'A':
      {
        static const uint8_t g[] = { 0x18, 0x3C, 0x66, 0x66, 0x7E, 0x66, 0x66, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'B':
      {
        static const uint8_t g[] = { 0x7C, 0x66, 0x66, 0x7C, 0x66, 0x66, 0x7C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'C':
      {
        static const uint8_t g[] = { 0x3C, 0x66, 0x60, 0x60, 0x60, 0x66, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'D':
      {
        static const uint8_t g[] = { 0x78, 0x6C, 0x66, 0x66, 0x66, 0x6C, 0x78, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'E':
      {
        static const uint8_t g[] = { 0x7E, 0x60, 0x60, 0x7C, 0x60, 0x60, 0x7E, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'F':
      {
        static const uint8_t g[] = { 0x7E, 0x60, 0x60, 0x7C, 0x60, 0x60, 0x60, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'G':
      {
        static const uint8_t g[] = { 0x3C, 0x66, 0x60, 0x6E, 0x66, 0x66, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'H':
      {
        static const uint8_t g[] = { 0x66, 0x66, 0x66, 0x7E, 0x66, 0x66, 0x66, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'I':
      {
        static const uint8_t g[] = { 0x3C, 0x18, 0x18, 0x18, 0x18, 0x18, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'J':
      {
        static const uint8_t g[] = { 0x1E, 0x0C, 0x0C, 0x0C, 0x0C, 0x6C, 0x38, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'K':
      {
        static const uint8_t g[] = { 0x66, 0x6C, 0x78, 0x70, 0x78, 0x6C, 0x66, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'L':
      {
        static const uint8_t g[] = { 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x7E, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'M':
      {
        static const uint8_t g[] = { 0x63, 0x77, 0x7F, 0x6B, 0x63, 0x63, 0x63, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'N':
      {
        static const uint8_t g[] = { 0x66, 0x76, 0x7E, 0x7E, 0x6E, 0x66, 0x66, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'O':
      {
        static const uint8_t g[] = { 0x3C, 0x66, 0x66, 0x66, 0x66, 0x66, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'P':
      {
        static const uint8_t g[] = { 0x7C, 0x66, 0x66, 0x7C, 0x60, 0x60, 0x60, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'Q':
      {
        static const uint8_t g[] = { 0x3C, 0x66, 0x66, 0x66, 0x6A, 0x6C, 0x36, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'R':
      {
        static const uint8_t g[] = { 0x7C, 0x66, 0x66, 0x7C, 0x6C, 0x66, 0x63, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'S':
      {
        static const uint8_t g[] = { 0x3C, 0x66, 0x60, 0x3C, 0x06, 0x66, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'T':
      {
        static const uint8_t g[] = { 0x7E, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'U':
      {
        static const uint8_t g[] = { 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'V':
      {
        static const uint8_t g[] = { 0x66, 0x66, 0x66, 0x66, 0x66, 0x3C, 0x18, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'W':
      {
        static const uint8_t g[] = { 0x63, 0x63, 0x63, 0x6B, 0x7F, 0x77, 0x63, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'X':
      {
        static const uint8_t g[] = { 0x66, 0x66, 0x3C, 0x18, 0x3C, 0x66, 0x66, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'Y':
      {
        static const uint8_t g[] = { 0x66, 0x66, 0x66, 0x3C, 0x18, 0x18, 0x18, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'Z':
      {
        static const uint8_t g[] = { 0x7E, 0x06, 0x0C, 0x18, 0x30, 0x60, 0x7E, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }

    // ---- Küçük harfler ----
    case 'a':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x3C, 0x06, 0x3E, 0x66, 0x3E, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'b':
      {
        static const uint8_t g[] = { 0x60, 0x60, 0x7C, 0x66, 0x66, 0x66, 0x7C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'c':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x3C, 0x60, 0x60, 0x60, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'd':
      {
        static const uint8_t g[] = { 0x06, 0x06, 0x3E, 0x66, 0x66, 0x66, 0x3E, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'e':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x3C, 0x66, 0x7E, 0x60, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'f':
      {
        static const uint8_t g[] = { 0x1C, 0x30, 0x30, 0x7C, 0x30, 0x30, 0x30, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'g':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x3E, 0x66, 0x66, 0x3E, 0x06, 0x3C };
        memcpy(glyph, g, 8);
        break;
      }
    case 'h':
      {
        static const uint8_t g[] = { 0x60, 0x60, 0x7C, 0x66, 0x66, 0x66, 0x66, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'i':
      {
        static const uint8_t g[] = { 0x18, 0x00, 0x38, 0x18, 0x18, 0x18, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'j':
      {
        static const uint8_t g[] = { 0x0C, 0x00, 0x1C, 0x0C, 0x0C, 0x0C, 0x6C, 0x38 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'k':
      {
        static const uint8_t g[] = { 0x60, 0x60, 0x6C, 0x78, 0x70, 0x78, 0x6C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'l':
      {
        static const uint8_t g[] = { 0x38, 0x18, 0x18, 0x18, 0x18, 0x18, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'm':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x66, 0x7F, 0x7F, 0x6B, 0x63, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'n':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x7C, 0x66, 0x66, 0x66, 0x66, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'o':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x3C, 0x66, 0x66, 0x66, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'p':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x7C, 0x66, 0x66, 0x7C, 0x60, 0x60 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'q':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x3E, 0x66, 0x66, 0x3E, 0x06, 0x06 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'r':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x6C, 0x76, 0x60, 0x60, 0x60, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 's':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x3E, 0x60, 0x3C, 0x06, 0x7C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 't':
      {
        static const uint8_t g[] = { 0x30, 0x30, 0x7C, 0x30, 0x30, 0x30, 0x1C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'u':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x66, 0x66, 0x66, 0x66, 0x3E, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'v':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x66, 0x66, 0x66, 0x3C, 0x18, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'w':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x63, 0x6B, 0x7F, 0x3E, 0x36, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'x':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x66, 0x3C, 0x18, 0x3C, 0x66, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 'y':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x66, 0x66, 0x66, 0x3E, 0x06, 0x3C };
        memcpy(glyph, g, 8);
        break;
      }
    case 'z':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x7E, 0x0C, 0x18, 0x30, 0x7E, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }

    // ---- Noktalama ----
    case '!':
      {
        static const uint8_t g[] = { 0x18, 0x3C, 0x3C, 0x18, 0x18, 0x00, 0x18, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case '?':
      {
        static const uint8_t g[] = { 0x3C, 0x66, 0x06, 0x0C, 0x18, 0x00, 0x18, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case '.':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case ',':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x30 };
        memcpy(glyph, g, 8);
        break;
      }
    case '-':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case ':':
      {
        static const uint8_t g[] = { 0x00, 0x18, 0x18, 0x00, 0x00, 0x18, 0x18, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case ';':
      {
        static const uint8_t g[] = { 0x00, 0x18, 0x18, 0x00, 0x00, 0x18, 0x18, 0x30 };
        memcpy(glyph, g, 8);
        break;
      }
    case '\'':
      {
        static const uint8_t g[] = { 0x18, 0x18, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case '"':
      {
        static const uint8_t g[] = { 0x66, 0x66, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case '(':
      {
        static const uint8_t g[] = { 0x0C, 0x18, 0x30, 0x30, 0x30, 0x18, 0x0C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case ')':
      {
        static const uint8_t g[] = { 0x30, 0x18, 0x0C, 0x0C, 0x0C, 0x18, 0x30, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case '/':
      {
        static const uint8_t g[] = { 0x06, 0x0C, 0x18, 0x30, 0x60, 0x00, 0x00, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case '\\':
      {
        static const uint8_t g[] = { 0x60, 0x30, 0x18, 0x0C, 0x06, 0x00, 0x00, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case '+':
      {
        static const uint8_t g[] = { 0x00, 0x18, 0x18, 0x7E, 0x18, 0x18, 0x00, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case '=':
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x7E, 0x00, 0x7E, 0x00, 0x00, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case ' ': break;
    default: break;
  }
}

// Azerbaycan özel karakterleri (Unicode)
inline void x5hGetFontGlyphAz(uint16_t code, uint8_t glyph[8]) {
  memset(glyph, 0, 8);
  switch (code) {
    case 0x0259:  // ə
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x3C, 0x06, 0x3E, 0x66, 0x3E, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 0x011F:  // ğ
      {
        static const uint8_t g[] = { 0x0C, 0x00, 0x3E, 0x66, 0x66, 0x3E, 0x06, 0x3C };
        memcpy(glyph, g, 8);
        break;
      }
    case 0x0131:  // ı
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x38, 0x18, 0x18, 0x18, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 0x00F6:  // ö
      {
        static const uint8_t g[] = { 0x24, 0x00, 0x3C, 0x66, 0x66, 0x66, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 0x00FC:  // ü
      {
        static const uint8_t g[] = { 0x24, 0x00, 0x66, 0x66, 0x66, 0x66, 0x3E, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 0x00E7:  // ç
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x3C, 0x60, 0x60, 0x60, 0x3C, 0x18 };
        memcpy(glyph, g, 8);
        break;
      }
    case 0x015F:  // ş
      {
        static const uint8_t g[] = { 0x00, 0x00, 0x3E, 0x60, 0x3C, 0x06, 0x7C, 0x18 };
        memcpy(glyph, g, 8);
        break;
      }

    // Büyük harfler
    case 0x018F:  // Ə
    case 0x04D8:
      {
        static const uint8_t g[] = { 0x3C, 0x66, 0x60, 0x7C, 0x60, 0x66, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 0x011E:  // Ğ
      {
        static const uint8_t g[] = { 0x0C, 0x3C, 0x66, 0x60, 0x6E, 0x66, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 0x0130:  // İ
      {
        static const uint8_t g[] = { 0x18, 0x00, 0x3C, 0x18, 0x18, 0x18, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 0x00D6:  // Ö
      {
        static const uint8_t g[] = { 0x66, 0x3C, 0x66, 0x66, 0x66, 0x66, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 0x00DC:  // Ü
      {
        static const uint8_t g[] = { 0x66, 0x00, 0x66, 0x66, 0x66, 0x66, 0x3C, 0x00 };
        memcpy(glyph, g, 8);
        break;
      }
    case 0x00C7:  // Ç
      {
        static const uint8_t g[] = { 0x3C, 0x66, 0x60, 0x60, 0x60, 0x66, 0x3C, 0x18 };
        memcpy(glyph, g, 8);
        break;
      }
    case 0x015E:  // Ş
      {
        static const uint8_t g[] = { 0x3C, 0x66, 0x60, 0x3C, 0x06, 0x66, 0x3C, 0x18 };
        memcpy(glyph, g, 8);
        break;
      }

    default: break;
  }
}

#endif