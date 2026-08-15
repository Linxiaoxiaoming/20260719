#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>
#include <stdbool.h>
#include <pthread.h>

#define LINE_LEN 256
char bufferA[LINE_LEN];
char bufferB[LINE_LEN];

// bufferA同步
pthread_mutex_t mutexA = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condA   = PTHREAD_COND_INITIALIZER;
int bufA_flag = 0;    // 0空 1有数据

// bufferB同步
pthread_mutex_t mutexB = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condB   = PTHREAD_COND_INITIALIZER;
int bufB_flag = 0;    // 0空 1有数据

FILE *fp_in;
FILE *fp_out;
bool file_eof = false;  

// 线程1：读取ip.log，填充bufferA
void *thread_read(void *arg)
{
	char line[LINE_LEN];
	while(fgets(line, LINE_LEN, fp_in) != NULL)
	{
		pthread_mutex_lock(&mutexA);
		// bufferA有数据，等待线程2消费
		while(bufA_flag == 1)
		{
			pthread_cond_wait(&condA, &mutexA);
		}
		strcpy(bufferA, line);
		bufA_flag = 1;
		pthread_cond_signal(&condA); //唤醒线程2
		pthread_mutex_unlock(&mutexA);
	}
	// 文件读完，设置结束标志，唤醒线程2
	pthread_mutex_lock(&mutexA);
	file_eof = true;
	pthread_cond_signal(&condA);
	pthread_mutex_unlock(&mutexA);
	printf("线程1 文件读取完毕\n");
	return NULL;
}

// 线程2：过滤上海IP
void *thread_filter(void *arg)
{
	char temp[LINE_LEN];
	while(true)
	{
		// 取出bufferA数据
		pthread_mutex_lock(&mutexA);
		while(bufA_flag == 0 && !file_eof)
		{
			pthread_cond_wait(&condA, &mutexA);
		}

		// 文件读完并且没有剩余数据，退出
		if(file_eof && bufA_flag == 0)
		{
			pthread_mutex_unlock(&mutexA);
			// 通知线程3任务结束
			pthread_mutex_lock(&mutexB);
			pthread_cond_signal(&condB);
			pthread_mutex_unlock(&mutexB);
			break;

		}

		strcpy(temp, bufferA);
		bufA_flag = 0;
		pthread_cond_signal(&condA);
		pthread_mutex_unlock(&mutexA);

		// 判断是否上海IP
		if(strstr(temp, "[上海]") != NULL)
		{
			pthread_mutex_lock(&mutexB);
			while(bufB_flag == 1)
			{
				pthread_cond_wait(&condB, &mutexB);
			}
			strcpy(bufferB, temp);
			bufB_flag = 1;
			pthread_cond_signal(&condB); //唤醒线程3
			pthread_mutex_unlock(&mutexB);
		}
		// 非上海IP直接丢弃，不操作bufferB
		
	}
	printf("线程2 过滤任务结束\n");
	return NULL;
}

// 线程3：bufferB写入result.log
void *thread_write(void *arg)
{
	while(true)
	{
		pthread_mutex_lock(&mutexB);

        while(bufB_flag == 0)
		{
			pthread_cond_wait(&condB, &mutexB);
			// 线程2已经退出，无新数据，退出写线程
			if(file_eof && bufA_flag == 0)
			{
				pthread_mutex_unlock(&mutexB);
				goto write_exit;
			}
		}
		fputs(bufferB, fp_out);
		fflush(fp_out);
	    bufB_flag = 0;
		pthread_cond_signal(&condB); 
		pthread_mutex_unlock(&mutexB);
	}
	write_exit:
	printf("线程3 写入任务结束\n");
	return NULL;
}

int main (void)
{
	pthread_t tids[3];
	fp_in = fopen("ip.log", "r");
	fp_out = fopen("result.log", "w");
	if(fp_in == NULL || fp_out == NULL)
	{
		perror("open file failed");
		return -1;
	}

	pthread_create(&tids[0], NULL, thread_read, NULL);
	pthread_create(&tids[1], NULL, thread_filter, NULL);
	pthread_create(&tids[2], NULL, thread_write, NULL);
	
	pthread_join(tids[0], NULL);
	pthread_join(tids[1], NULL);
	pthread_join(tids[2], NULL);


	fclose(fp_in);
	fclose(fp_out);
	printf("全部任务完成！\n");
	return 0;
}
