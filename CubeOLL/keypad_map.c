#include "keypad_map.h"

int MapKeyToDigitChar(int ch) {
    switch (ch) {
    case '0': case 'M': case 'm': return '0';
    case '1': case 'J': case 'j': return '1';
    case '2': case 'K': case 'k': return '2';
    case '3': case 'L': case 'l': return '3';
    case '4': case 'U': case 'u': return '4';
    case '5': case 'I': case 'i': return '5';
    case '6': case 'O': case 'o': return '6';
    case '7':                     return '7';
    case '8':                     return '8';
    case '9':                     return '9';
    default:                      return -1;
    }
}

int MapKeyToDigitValue(int ch) {
    int mapped = MapKeyToDigitChar(ch);
    if (mapped < 0) {
        return -1;
    }
    return mapped - '0';
}