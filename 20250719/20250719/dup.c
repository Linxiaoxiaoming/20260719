#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main (){

	// 打开aa文件
	int fd_aa = open("aa",O_RDWR);
	if (-1==fd_aa){
		perror("open aa fail");
		return 1;
	}

	// 复制一份标准输出文件的文件描述符
	int fd_s = dup(STDOUT_FILENO);

	// 让STDOUT_FILENO指向aa文件
	dup2(fd_aa,STDOUT_FILENO);

	// 调用printf函数
	printf("this is a test.\n");

	// 关闭aa和标准输出文件
	close (fd_aa);
	close(fd_s);
	return 0;
}

