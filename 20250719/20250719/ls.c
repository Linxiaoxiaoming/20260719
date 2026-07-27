#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>

// 进入文件夹
void walkDir(char* path){
	// 打开文件夹
	DIR* d =opendir(path);
	if (NULL == d){
		perror("opendir fail");
		return ;
	}

	// 循环读取每一条记录项
	struct dirent* dr =  NULL;
	while (1) {
		// 读取一条记录项
		dr = readdir(d);
		// 判断返回值是否为空
		if (NULL == dr) {
			// 空，就跳出循环
			break;
		} else {
			// 读到内容，判断如果是..或者.，就跳过不打印
			if (strcmp(dr->d_name,".")==0|strcmp(dr->d_name,"..")==0){
				continue;
			}

			// 打印文件名
			printf ("%s",dr->d-name);

		}
	}


// 关闭文件夹
closedir (d);

}

// 打印指定路径
void printPath(char* Path){
	// 判断路径是否存在，并且获取路径的属性
	struct stat st;

	// 判断是不是文件夹，如果是文件夹，进入文件夹
	if (-1==stat(Path,&st){
		perror("stat fail");
		return;
	}
	// 如果不是文件夹，就直接打印
	if ((st.st_mode &S_IFMT)==S_IFDIR){
		walkDir(Path);
		printf ("%s\n",Path);

	}
}

int main(){
	// 判断是否是1个参数，就是打印当前路径
	if (1==argc){
		printPath(".");
	}else if (2==argc){
		// 2个参数，就是打印1个指定路径
		printPath(agrv[1]);
	}else if {
		// 其他，循环打印每个路径
		for (int i=1;i<argc;i++){
			printf ("%s:\n",argv[i]);
			printPath(argv[i]);
			printf ("\n\n");
		}

	}
	printf ("\n");

	return 0;
}
