//#include "s2a.h"
//
//void s2a(int arr[], int num, int len) {
//    for (int i = len - 1; i >= 0; i--) {
//        arr[i] = num % 10;
//        num /= 10;
//    }
//}
//#include <stdio.h>
//#include <math.h>
//int s2a(int a[], long num, int l) {
//    if (num < (long)pow(10, l)) {
//        for (int i = 0; i < l; i++) {
//            a[i] = num % 10;
//            num /= 10;
//        }
//        return 0;
//    }
//    else {
//        printf("too large number.\n");
//        return 1;
//    }
//}

#include "cube.h"
#include <stdio.h>
#include <limits.h>
#include "s2a.h"

int s2a(int a[], long num, int l) {
    //SetConsoleOutputCP(CP_UTF8);
    //SetConsoleCP(CP_UTF8); // 如需控制台输入也按 UTF-8 处理
    long maxLimit = 1;
    int i = 0;

    if (a == NULL || l <= 0 || l > 9 || num < 0) {
        printf("参数无效或数值越界。\n");
        return 1;
    }

    for (i = 0; i < l; i++) {
        if (maxLimit > LONG_MAX / 10) {
            printf("位数过多，超出长整型范围。\n");
            return 1;
        }
        maxLimit *= 10;
    }

    if (num >= maxLimit) {
        printf("数值超出指定位数上限。\n");
        return 1;
    }

    for (i = 0; i < l; i++) {
        a[i] = (int)(num % 10);
        num /= 10;
    }

    return 0;
}

int ArrayClear(int ca[], long posNum, int ComOCvn) {
    int corner[4], line[4];
    s2a(ca, posNum, 8);
    for (int i = 0; i < 8; i++) {
        if (i < 4) {
            if (ca[i] > 1) ca[i] = 1;
            line[i] = ca[3 - i];
        }
        else {
            if (ca[i] > 2) ca[i] = 2;
            corner[i - 4] = ca[11 - i];
        }
    }
    if (ComOCvn == 1) {
        A4toA8(ca, corner, line);
    }
    return 0;
}

int A4toA8(int a[], int pC[], int pL[]){
    //int temp[8];
    /*for (int i = 0; i < 8; i++)
        temp[i] = ca[i];*/
    a[7] = pC[0];
    a[6] = pL[0];
    a[5] = pC[1];
    a[4] = pL[1];
    a[3] = pL[3];
    a[2] = pC[2];
    a[1] = pL[2];
    a[0] = pC[3];
    return 0;
}

int a2i(const int a[]) {
    int i, posNum = 0;
    for (i = 7; i >= 0; i--)
        posNum = posNum * 10 + a[i];
    return posNum;
}

int ArRotate(int a[]) {
    int i, temp[8];
    for (i = 0; i < 8; i++)
        temp[i] = a[i];
    a[7] = temp[2];
    a[6] = temp[4];
    a[5] = temp[7];
    a[4] = temp[1];
    a[3] = temp[6];
    a[2] = temp[0];
    a[1] = temp[3];
    a[0] = temp[5];
    return 0;
}

int A8toA4(int PCorner[], int PLine[], long NPosNum) {
    int temp;
    int NPos[8];
    s2a(NPos, NPosNum, 8);
    /*reading habit is continuous from 1 to 8,
    so adjust corner elements to 1 3 6 8, line elements to 2 4 5 7
    C0 L0 C1 L1 L3 C2 L2 C3 -> C0 L0 C1 L1 C2 L2 C3 L3 -> CCCCLLLL*/
    temp = NPos[3];
    for (int i = 3; i > 0; i--)
        NPos[i] = NPos[i - 1];
    NPos[0] = temp;
    for (int i = 0; i < 4; i++) {
        PCorner[i] = NPos[7 - 2 * i];
        PLine[i] = NPos[6 - 2 * i];
    }
    return 0;
}

