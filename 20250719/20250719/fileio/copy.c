#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main (int argc,char* argv[]){
	// 判断参数个数是否合法，参数只能是3个
	if (3!=argc){
		printf ("paramater error\n");
		return 1;
	}

	// 打开源文件，以只读方式，不存在就报错，失败结束程序
	int fd_src = open("src",O_RDONLY);
	if (-1==fd_src){
		perror("open src fail");
		return 1;
	}

	// 打开目的文件，以只写方式，不存在就创建，存在长度截断为0，权限0666，失败关闭源文件，结束程序
	umask(0000);
	int fd_dst = open(argv[2],O_WRONLY|O_CREAT|O_TRUNC,0666);
	if (-1==fd_dst){
		perror("open dst fail");
		close (fd_src);
		return 1;

	}
	// 循环从源文件中读取数据，判断返回值，
	int len =-1;
	char buf[100]="";
	while (1){
		len =read(fd_src,buf,sizeof(buf));
		if (0==len){
			// 等于0就结束循环
			break;
		}else if (len>0){
			// 大于0把读取到的数据写入目的文件中
			write (fd_dst,buf,len);
		}else {
			// 其他就是失败，打印错误日志，结束循环
			perror("read fail");
			break;
		}
	}
	// 退出循环后，关闭源文件和目标文件
	close (fd_src);
	close (fd_dst);

	return 0;
}
