#ifndef CUBE_H_
#define CUBE_H_ 

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <conio.h>
#include <windows.h>

typedef int ArI[8];
typedef int SArI[4];

int mygetch(void);
void relocate(int[], int[], int);
void ForBackRotate(int[], int, int);
void dis(int[], int[]);
int ReadFromText(int, FILE*);
void ShutdownDisplay(void);
int MatchList(int [], int []);
int ReadMappedInt(int*);
void SetDisplayFormula(const char*);
#endif
