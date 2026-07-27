#include "process_copy.h"

int process_create(char *srcfile, char *destfile, int pronum, int blocksize)
{
	pid_t pid;
	char stroffset[16];
	char strblock[16];
	for(int i = 0; i < pronum; i++)
	{
		pid = fork();
		if(pid == 0)
		{
			int offset = i * blocksize;
			sprintf(stroffset, "%d", offset);
			sprintf(strblock, "%d", blocksize);
			execl("/home/colin/20250719/process_copy/Mod/copy","copy", srcfile, destfile, strblock, stroffset, NULL);
			perror("execl 调用失败");
			exit(1);

		}
	}
	for (int i=0;i<pronum;i++)
	{
		waitpid(-1, NULL, 0);

	}
	return 0;
}
