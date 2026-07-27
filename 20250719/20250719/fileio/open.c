#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main(){
	// 打开aa文件
	int fd_aa = open("aa",O_RDONLY);
	if (-1 == fd_aa){
		perror("open aa fail");
		return 1;
	}

	// 打印aa文件的文件描述符
	printf("fd_aa=%d\n",fd_aa);

	// 打开bb文件
	int fd_bb = open("bb",O_RDONLY);
	if (-1 == fd_bb){
		perror("open bb fail");
		close(fd_bb);
		return 1;
	}
	// 打印bb文件的文件描述符
	printf ("fd_bb=%d\n",fd_bb);
	
	// 关闭aa文件
	close(fd_aa);

	// 打开cc文件
	int fd_cc = open("cc",O_RDONLY);
	if (-1 == fd_cc){
		perror("open cc fail");
		close (fd_bb);
		return 1;
	}
	// 打印cc文件的文件描述符
	printf ("fd_cc=%d\n",fd_cc);

	// 关闭bb和cc文件
	close (fd_bb);
	close (fd_cc);
	return 0;
}
