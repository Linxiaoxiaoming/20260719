#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MIN_PROCESS_NUM 5
#define MAX_PROCESS_NUM 100

int Pram_check(int argc, char *srcfile, int pronum);
int busines_curr(char *srcfile, int pronum);int process_create(char *srcfile, char *destfile, int pronum, int blocksize);
