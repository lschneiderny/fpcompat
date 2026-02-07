#include "../include/common.h"
#include <stdio.h>
#include "../include/file.h"
#include <string.h>
#include <fcntl.h>
#include <stdlib.h>


int create_file(char *fp)
{
  char* dbPath;
  char* logPath;
  char* filePath;

  int fd = creat(fp, O_CREAT);
	if (fd == -1) {
		perror("Error creating file");
		return 1;
	}

  return fd;
}


