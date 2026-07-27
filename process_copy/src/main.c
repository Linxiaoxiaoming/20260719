#include "process_copy.h"

int main (int argc,char *argv[])
{
	int pronum = 5;
	if (argc == 4)
	{
		pronum = atoi(argv[3]);

	}
	char *src = argv[1];
	char *dst = argv[2];

	if(Pram_check(argc, src, pronum) != 0)
	{
		return -1;

	}
	int blk = busines_curr(src, pronum);
	process_create(src, dst, pronum, blk);
	printf("success\n");
	return 0;

}

