#ifndef KEYPAD_MAP_H_
#define KEYPAD_MAP_H_

/*
 * 将笔记本映射键转换为数字字符 '0'..'9'：
 *   M/m -> '0', J/j -> '1', K/k -> '2', L/l -> '3',
 *   U/u -> '4', I/i -> '5', O/o -> '6',
 *   '7'..'9' -> 原样返回。
 * 未匹配则返回 -1。
 */
int MapKeyToDigitChar(int ch);

/*
 * 直接返回数值 0..9；未匹配则返回 -1。
 */
int MapKeyToDigitValue(int ch);

#endif
