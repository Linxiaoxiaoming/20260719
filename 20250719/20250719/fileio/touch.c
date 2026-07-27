#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main (int argc,char *argv[]){
	// 判断参数个数是否合法argc<2
	if (argc<2){
		printf ("paramater error\n");
		return 1;
	}

	// 循环创建文件，i从1开始，到小于argc结束，创建成功就关闭，失败就打印错误日志
	int fd =-1;
	umask(0000);
	for (int i=1;i<argc;i++){
		fd = open(argv[i], O_CREAT,0666);
		if (-1==fd){
			perror ("open fail");
			continue;
			}
			close (fd);

	}
	return 0;
}

