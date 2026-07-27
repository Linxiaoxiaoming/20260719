#include "process_copy.h"

int busines_curr(char *srcfile, int pronum)
{
	int fd = open(srcfile, O_RDONLY);

	int size = lseek(fd, 0, SEEK_END);
	close (fd);
	if (size % pronum == 0)
	{
		return size / pronum;
	}
	else
	{
		return size / pronum + 1;
	}
}
