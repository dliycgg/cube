#include "cube.h"
#include "s2a.h"
#include "keypad_map.h"

ArI ChgLocCorner, ChgLocLine;
int CLCornerNum, CLLineNum;
SArI PoseCorner, PoseLine;
int main (void){
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8); // 如需控制台输入也按 UTF-8 处理
	FILE *fptr, *fpptr;
	ArI NPos;
	//SArI PoseCorner, PoseLine;
	long arrList[57], Nlist;
	int i, ActRange = 1, ActNum, ShowNPosNum, line, matchNum;
	char ch,  formulaList[57][30], *formule = NULL, formulaLabel[128];//, sw = 1
	for (i = 0; i < 4; i++) PoseCorner[i] = PoseLine[i] = 0;	
	for (i = 0; i < 8; i++) NPos[i] = ChgLocCorner[i] = ChgLocLine[i] = 0;
	for (i = 0; i < 3; i++) ChgLocCorner[i] = ChgLocLine[i] = 3-i;
	fptr = fopen("actlist.txt", "r"); 
	fpptr = fopen("pf_list.txt", "r");
	if (fpptr == NULL) {
		printf("无法打开 pf_list.txt\n");
		return -1;
	}
	rewind(fpptr);
	for (int i = 0; i < 57; i++) {		
		//arrList[i] = Nlist;
		if (fscanf(fpptr, " %d %ld %29s", &line, &Nlist, formulaList[i]) != 3) {
			printf("在第 %d 行前遇到文件尾或格式错误。\n", i + 1);
			return -1;
		}
		arrList[i] = Nlist;
	}
	
	while (ActRange){
		ShowNPosNum = 1;
		printf ("select 1p 3a 8t 2r 4G 5= 6F : ");
		ch = mygetch ();
		//ActNum = ch - '0';
		ActNum = MapKeyToDigitValue(ch);
		//printf ("%c\n", ch);
		if (ActNum >= 0) {
			printf("%d\n", ActNum);
		}
		else {
			printf("%c\n", ch);
		}
		switch (ActNum){
            case 1:	{ //{}cannot be omitted?
				int NPNum;
				//int i, temp;
				printf ("混排法输入8位数字(refer OLL charts,0:loaded): ");
				//if(scanf ("%ld", &NPNum) == 0)
				if (ReadMappedInt(&NPNum) != 0) {
					printf("混排法输入无效，请重试。\n");
					break;
				}
				//	printf("wrong input\n");
				//while (getchar () != '\n');               
				A8toA4(PoseCorner, PoseLine, NPNum);
				dis(PoseCorner, PoseLine);
		        //ShowNPosNum = 0;
				break;
			}
			
			case 8: 
			case 2:
			case 6: 
		        relocate(PoseCorner, PoseLine, ActNum);
				dis(PoseCorner, PoseLine);
				break;			
			case 5: {
				int arr[8];
				A4toA8(arr, PoseCorner, PoseLine);
				matchNum = MatchList(arr, arrList);
				if (matchNum >= 0 && matchNum < 57) {
					int formulaNo = matchNum + 1;

					if (fptr != NULL) {
						ReadFromText(formulaNo, fptr);
						s2a(ChgLocCorner, CLCornerNum, 8);
						s2a(ChgLocLine, CLLineNum, 8);
					}

					formule = formulaList[matchNum];
					snprintf(formulaLabel, sizeof(formulaLabel), "%d:%s", formulaNo, formule);
					SetDisplayFormula(formulaLabel);
					printf("---公式已加载！！！\n%s\n", formulaLabel);
				}
				break;
			}
			case 4:
				relocate(PoseCorner, PoseLine, 6);
				relocate(PoseCorner, PoseLine, 6);
				relocate(PoseCorner, PoseLine, 6);
				dis(PoseCorner, PoseLine);
				break;
			case 9: {
				int arr[8];
				int N;
				printf("集中法输入8位整数: ");
				//scanf("%ld", &N);
				if (ReadMappedInt(&N) != 0) {
					printf("集中法输入无效，请重试。\n");
					break;
				}
				ArrayClear(arr, N, 1);
				matchNum = MatchList(arr, arrList);
				if (matchNum >= 0 && matchNum < 57) {
					formule = formulaList[matchNum];
				//	printf("%d:%s\n", matchNum + 1, formule);				
					snprintf(formulaLabel, sizeof(formulaLabel), "%d:%s", matchNum + 1, formule);
					SetDisplayFormula(formulaLabel);
					printf("%s\n", formulaLabel);
				}
				//printf("%ld: \n", Nlist);
				//scanf("%ld", &N);
				//ShowNPosNum = 0;
				//ActRange = 0;
				break;
			}
			case 3: {
				int line = 0;
				//SArI ChgCorner, ChgLine;
				printf("ChangeChart(0 only for check):");
				//scanf("%d", &line);
				//line = ActRange;
				//while (getchar () != '\n');
				if (ReadMappedInt(&line) != 0) {
					printf("公式输入无效，请重试。\n");
					break;
				}
				/*for (i = 0; i < 4; i++) {
					PoseCorner[i] = 0;
					PoseLine[i] = 0;
				}*/
				ReadFromText(line, fptr);
				s2a(ChgLocCorner, CLCornerNum, 8);
				s2a(ChgLocLine, CLLineNum, 8);
				/*for (i = 0;i < 4;i++)
					ChgCorner[i] = ChgLine[i] = 0;
				relocate(ChgCorner, ChgLine, 2);
				dis (ChgCorner, ChgLine);*/

				/*relocate(PoseCorner, PoseLine, 2);
				dis(PoseCorner, PoseLine);*/
				formule = formulaList[line - 1];
				//printf("%d:%s\n", line, formule);
				snprintf(formulaLabel, sizeof(formulaLabel), "%d:%s", line, formule);
				SetDisplayFormula(formulaLabel);
				printf("%s\n", formulaLabel);
				break;
			}
			case 7: {
				int arr[8];
				//long N;
				/*printf("8位整数: ");
				scanf("%ld", &N);*/
				A4toA8(arr, PoseCorner, PoseLine);
				//N = a2i(arr);
				//ArrayClear(arr, N, 0);
				matchNum = MatchList(arr, arrList);				
				if (matchNum >= 0 && matchNum < 57) {
					formule = formulaList[matchNum];
					printf("---公式未加载。\n%d:%s\n", matchNum + 1, formule);
				}
				/*snprintf(formulaLabel, sizeof(formulaLabel), "%d:%s", matchNum + 1, formule);
				SetDisplayFormula(formulaLabel);
				printf("%s\n", formulaLabel);*/
				//ShowNPosNum = 0;
				break;
			}
			case 0: {
				//ShowNPosNum = 0;
				ActRange = 0;
				break;
			}
            default:
				printf("not right input.\n");                
		}
        /* reverse to reading habit continuous 将显示顺序调整为 C0 L0 C1 L1 L3 C2 L2 C3 */
		if (ShowNPosNum){
			int a[8];
			printf("pic number: ");	
			A4toA8(a, PoseCorner, PoseLine);
			for (int i = 7; i >= 0; i--)
				printf("%d", a[i]);
			/*for (i = 0;i < 4;i++){
				if (i == 2) {
					printf("%d", PoseLine[3]);
				}
				printf ("%d", PoseCorner[i]);
				if (i != 3) { 
					printf("%d", PoseLine[i]); 
				}
			}*/
			printf ("\n");
		}
		//if (ShowNPosNum) dis (PoseCorner, PoseLine);
	}
	fclose(fptr);
	fclose(fpptr);
	ShutdownDisplay();
	return 0;
}
int MatchList(int ar[], int arList[]) {
	const char *const rotationLabels[4] = {
		"标准",
		"前翻",
		"中翻",
		"后翻"
	};
	int i, N, matched = 0;
		//, pC[4], pL[4];
	N = a2i(ar);
	//printf("整理后的位置数字为：%ld\n", N);
	for (int rot = 0; rot < 4 && !matched; rot++) {
		for (i = 0; i < 57; i++) {
			if (N == arList[i]) {
				printf("[%s]第%d号图形匹配成功", rotationLabels[rot], i + 1);
				A8toA4(PoseCorner, PoseLine, N);
				dis(PoseCorner, PoseLine);
				matched = 1;
				break;
			}
		}
		if (!matched) {
			ArRotate(ar);
			N = a2i(ar);
			//	printf("整理后的位置数字为：%ld\n", N);
		}

	}
	if (!matched) {
		printf("no matched!\n");
		return -1;
	}
		
	return (i);
}