#include "process_copy.h"

int Pram_check(int argc, char *srcfile, int pronum)
{
	if (argc !=4)
	{
		printf("参数格式：./process_copy 源文件 目标文件 进程数量\n");
		return -1;

	}
	if (access(srcfile, F_OK|R_OK) == -1)
	{
		printf("源文件异常");
		return -1;

	}
	if (pronum < MIN_PROCESS_NUM || pronum > MAX_PROCESS_NUM)
	{
		printf("进程数范围：%d ~ %d\n", MIN_PROCESS_NUM, MAX_PROCESS_NUM);
		return -1;
	}
	return 0;

}
