#include "cube.h"
#include "s2a.h"
ArI ChgLocCorner, ChgLocLine;
int CLCornerNum, CLLineNum;
int main (void){
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8); // 如需控制台输入也按 UTF-8 处理
	FILE *fptr, *fpptr;
	ArI NPos;
	SArI PoseCorner, PoseLine;
	int i, ActRange = 1, ActNum, ShowNPosNum;
	char ch;//, sw = 1
	for (i = 0; i < 4; i++) PoseCorner[i] = PoseLine[i] = 0;	
	for (i = 0; i < 8; i++) NPos[i] = ChgLocCorner[i] = ChgLocLine[i] = 0;
	for (i = 0; i < 3; i++) ChgLocCorner[i] = ChgLocLine[i] = 3-i;
	fptr = fopen("actlist.txt", "r"); 
	fpptr = fopen("plist.txt", "r");
	while (ActRange){
		ShowNPosNum = 1;
		printf ("select 1p 3a 8t 2r 6g : ");
		ch = mygetch ();

		ActNum = ch - '0';
		printf ("%c\n", ch);
		switch (ActNum){
            case 1:	{ //{}cannot be omitted?
				long NPNum;
				int i, temp;
				printf ("Normal Pose(refer OLL charts,0:loaded): ");
				scanf ("%ld", &NPNum);
				//while (getchar () != '\n');								
                /*reading habit is continuous from 1 to 8,
				so adjust corner elements to 1 3 6 8, line elements to 2 4 5 7
				C0 L0 C1 L1 L3 C2 L2 C3 -> C0 L0 C1 L1 C2 L2 C3 L3*/
				/*s2a(NPos, NPosNum, 8);
				temp = NPos[3];
				for (i = 3;i > 0;i--)  
					NPos[i] = NPos[i-1];
				NPos[0] = temp;
				for (i = 0;i < 4;i++){
			 		PoseCorner[i] = NPos[7-2*i];
			 		PoseLine[i] = NPos[6-2*i];
				}	*/
				AArrange(PoseCorner, PoseLine, NPNum);
		        ShowNPosNum = 0;
				break;
			}
			case 3:{
				int line;// = 0;
				SArI ChgCorner, ChgLine;
				printf ("ChangeChart(0 only for check):");
				scanf ("%d", &line);
				//line = ActRange;
				//while (getchar () != '\n');
				for (i = 0; i < 4; i++) {
					PoseCorner[i] = 0;
					PoseLine[i] = 0;
				}
				
				ReadFromText (line, fptr);
				s2a (ChgLocCorner, CLCornerNum, 8);
				s2a (ChgLocLine, CLLineNum, 8);
			 	for (i = 0;i < 4;i++)
			 		ChgCorner[i] = ChgLine[i] = 0;
                relocate(ChgCorner, ChgLine, 2);
				dis (ChgCorner, ChgLine);
				
				/*relocate(PoseCorner, PoseLine, 2);
				dis(PoseCorner, PoseLine);*/
				break;
			}
			case 8: 
			case 2:
			case 6: 
		        relocate(PoseCorner, PoseLine, ActNum);	
				break;
			case 5: 
		        relocate(PoseCorner, PoseLine, 6);	
		        relocate(PoseCorner, PoseLine, 6);	
				break;
			case 4:
				relocate(PoseCorner, PoseLine, 6);
				relocate(PoseCorner, PoseLine, 6);
				relocate(PoseCorner, PoseLine, 6);
				break;
			case 9: {
				int line, num, arr[8], matched = 0;
				long N, Nlist, arrList[57];
				printf("8位整数: ");
				scanf("%ld", &N);
				ArrayClear(arr, N, 1);
				N = a2i(arr);
				//printf("整理后的位置数字为：%ld\n", N);
				rewind(fpptr);
				for (int i = 0; i < 57; i++) {
					num = fscanf(fpptr, " %d %ld ", &line, &Nlist);
					arrList[i] = Nlist;
					if ( num != 2) {						
						printf("在第 %d 行前遇到文件尾或格式错误。\n", num);
						return -1;
					}
					
				}
				//for (int i = 0; i < 57; i++) {
				//	 {
				//		//arrList[i] = Nlist;
				//		printf("第 %d 行数据：%ld \n", i,  arrList[i]);
				//	
				//	}
				//}
				const char* rotationLabels[4] = {
					"标准",
					"前翻",
					"中翻",
					"后翻"
				};
				for (int rot = 0; rot < 4 && !matched; rot++) {
					for (int i = 0; i < 57; i++) {
						if (N == arrList[i]) {
							printf("[%s]第%d号公式匹配成功\n", rotationLabels[rot], i + 1);
							AArrange(PoseCorner, PoseLine, N);
							dis(PoseCorner, PoseLine);
							matched = 1;
							break;
						}
					//	printf("这是第 %d 次尝试。%ld\n", i + 1, arrList[i]);
					}
					if (!matched) {
						ArRotate(arr);
						N = a2i(arr);
					//	printf("整理后的位置数字为：%ld\n", N);
					}
					
				}
				if (!matched)
					printf("no matched!\n");
				//printf("%ld: \n", Nlist);
				ShowNPosNum = 0;
				break;
			}
            default:
                ShowNPosNum = 0;
                ActRange = 0;
		}
        /* reverse to reading habit continuous 将显示顺序调整为 C0 L0 C1 L1 L3 C2 L2 C3 */
		if (ShowNPosNum){
			printf("pic number: ");
		//	fprintf(fpptr, "%d ", ActRange);
			for (i = 0;i < 4;i++){
				if (i == 2) {
					printf("%d", PoseLine[3]);
			//		fprintf(fpptr, "%d", PoseLine[3]);
				}
				printf ("%d", PoseCorner[i]);
			//	fprintf(fpptr, "%d", PoseCorner[i]);
				if (i != 3) { 
					printf("%d", PoseLine[i]); 
			//		fprintf(fpptr, "%d", PoseLine[i]);
				}
			}
			printf ("\n");// fprintf(fpptr, "\n");
		}
		//ActRange++;
		if (ActRange) dis (PoseCorner, PoseLine);						
	}
	fclose(fptr);
	fclose(fpptr);
	ShutdownDisplay();
	return 0;
}
