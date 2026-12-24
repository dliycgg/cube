//#include "s2a.h"
//
//void s2a(int arr[], int num, int len) {
//    for (int i = len - 1; i >= 0; i--) {
//        arr[i] = num % 10;
//        num /= 10;
//    }
//}
#include <stdio.h>
#include <math.h>
int s2a(int a[], long num, int l) {
    if (num < (long)pow(10, l)) {
        for (int i = 0; i < l; i++) {
            a[i] = num % 10;
            num /= 10;
        }
        return 0;
    }
    else {
        printf("too large number.\n");
        return 1;
    }
}

int ArrayClear(int ca[], long posNum, int ComOCvn) {
    int i;
    int temp[8];
    s2a(ca, posNum, 8);
    if (ComOCvn == 1) {
        for (i = 0; i < 8; i++)
            temp[i] = ca[i];
        ca[6] = temp[3];
        ca[5] = temp[6];
        ca[4] = temp[2];
        ca[3] = temp[0];
        ca[2] = temp[5];
        ca[0] = temp[4];
    }
    for (int i = 0; i < 8; i++) {
        if (i == 1 || i == 3 || i == 4 || i == 6) {
            if (ca[i] > 1) ca[i] = 1;
        }
        else
            if (ca[i] > 2) ca[i] = 2;

    }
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

int AArrange(int PCorner[], int PLine[], long NPosNum) {
    int temp;
    int NPos[8];
    s2a(NPos, NPosNum, 8);
    /*reading habit is continuous from 1 to 8,
    so adjust corner elements to 1 3 6 8, line elements to 2 4 5 7
    C0 L0 C1 L1 L3 C2 L2 C3 -> C0 L0 C1 L1 C2 L2 C3 L3*/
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

