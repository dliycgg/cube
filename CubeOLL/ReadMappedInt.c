//#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
//#include "keypad_map.h"
//
//int ReadMappedInt(int *outValue) {
//    char buffer[64];
//    char mapped[64];
//    size_t len = 0;
//    size_t outIdx = 0;
//    char *endPtr = NULL;
//    long value = 0;
//
//    if (outValue == NULL) {
//        return -1;
//    }
//
//    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
//        return -1;
//    }
//
//    len = strlen(buffer);
//    for (size_t i = 0; i < len && outIdx < sizeof(mapped) - 1; i++) {
//        unsigned char ch = (unsigned char)buffer[i];
//        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
//            continue;
//        }
//        if (ch == '-' && outIdx == 0) {
//            mapped[outIdx++] = '-';
//            continue;
//        }
//        int digitChar = MapKeyToDigitChar((int)ch);
//        if (digitChar < 0) {
//            return -1; // 遇到非法字符
//        }
//        mapped[outIdx++] = (char)digitChar;
//    }
//    mapped[outIdx] = '\0';
//
//    if (outIdx == 0 || (outIdx == 1 && mapped[0] == '-')) {
//        return -1;
//    }
//
//    value = strtol(mapped, &endPtr, 10);
//    if (*endPtr != '\0') {
//        return -1;
//    }
//
//    *outValue = (int)value;
//    return 0;
//}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include "keypad_map.h"

int ReadMappedInt(int* outValue) {
    char mapped[64];
    size_t outIdx = 0;
    char* endPtr = NULL;
    long value = 0;

    if (outValue == NULL) {
        return -1;
    }

    mapped[0] = '\0';

    while (1) {
        int ch = _getch();

        if (ch == '\r' || ch == '\n') {
            printf("\n");
            break;
        }

        if (ch == '\b') {
            if (outIdx > 0) {
                outIdx--;
                mapped[outIdx] = '\0';
                printf("\b \b");
            }
            continue;
        }

        if (ch == ' ' || ch == '\t') {
            continue;
        }

        if (ch == '-' && outIdx == 0) {
            if (outIdx < sizeof(mapped) - 1) {
                mapped[outIdx++] = '-';
                mapped[outIdx] = '\0';
                putchar('-');
            }
            continue;
        }

        int digitChar = MapKeyToDigitChar(ch);
        if (digitChar < 0) {
            printf("\n");
            return -1; // 遇到非法字符
        }

        if (outIdx < sizeof(mapped) - 1) {
            mapped[outIdx++] = (char)digitChar;
            mapped[outIdx] = '\0';
            putchar(digitChar); // 实时显示映射后的数字，而不是原字母
        }
    }

    if (outIdx == 0 || (outIdx == 1 && mapped[0] == '-')) {
        return -1;
    }

    value = strtol(mapped, &endPtr, 10);
    if (*endPtr != '\0') {
        return -1;
    }

    *outValue = (int)value;
    return 0;
}