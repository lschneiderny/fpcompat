#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

#include "../include/common.h"
#include "../include/parse.h"
#include <stdio.h>
#define HEADER_MAGIC 0x4c4c4144
#define NAME_LEN 256
#define ADDRESS_LEN 256





int create_db_header(struct dbheader_t **headerOut)
{
  struct dbheader_t *header = calloc(1, sizeof(struct dbheader_t));

  header->version = 0x1;
  header->count = 0;
  header->magic = HEADER_MAGIC;
  header->filesize = sizeof(struct dbheader_t);
  headerOut = &header;
  return STATUS_SUCCESS;
}

int validate_db_header(int fd, struct dbheader_t **headerOut)
{
  size_t byteVerify;
  struct dbheader_t header;

  byteVerify = read(fd, &header, sizeof(struct dbheader_t));
  printf("byteVerify: %zu\n", byteVerify);
  return byteVerify;
}

int read_employees(int fd, struct dbheader_t *, struct employee_t **employeesOut);

int output_file(int fd, struct dbheader_t *, struct employee_t *employees);
