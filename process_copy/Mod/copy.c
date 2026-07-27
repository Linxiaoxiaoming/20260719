#include "../include/process_copy.h"

int main(int argc,char *argv[])
{
	char *src = argv[1];
	char *dst = argv[2];
	int blocksize = atoi(argv[3]);
	int offset = atoi(argv[4]);

	int sfd = open(src,O_RDONLY);
	int dfd = open(dst, O_WRONLY|O_CREAT, 0644);

	lseek(sfd, offset, SEEK_SET);
    lseek(dfd, offset, SEEK_SET);

	char buf[4096];
	int n;
	int remain = blocksize;

	while (remain>0&&(n = read(sfd,buf,sizeof(buf)))>0){
		if (n>remain)
		{
			n = remain;
		}

		write(dfd,buf,n);
		remain = remain - n;

	}
	close(sfd);
	close(dfd);
	return 0;

}
