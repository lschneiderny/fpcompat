#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <getopt.h>
#include <unistd.h>
#include <string.h>
#include "../include/file.h"
#include "../include/common.h"
#include "../include/parse.h"
void print_header(struct dbheader_t **header) {

}
void print_usage(char *argv[]) {
  printf("usage: %s -n -f <database file>\n", argv[0]);
  printf("\t -n - create new database file\n");
  printf("\t -f - (required) path to database file\n");
}


int main(int argc, char *argv[])
{
  int c;
  bool newfile = false;

  char *usrinput = NULL;
  char *filepath = NULL;

  int dbfd;

  struct dbheader_t header;
  struct dbheader_t *headerPointer = &header;
  struct dbheader_t **headerData = &headerPointer;

  while ((c = getopt(argc, argv, "nf:")) != -1) {
    switch (c) {
      case 'n':
        newfile = true;
        break;
      case 'f':
        usrinput = optarg;
        break;
      case '?':
        printf("Unknown Options -%c\n", c);
        break;
      default:
        return -1;
    }
  }

  if (usrinput == NULL) {
    printf("Filepath is a required argument\n");
      print_usage(argv);
  }

  char* extcheck = strstr(usrinput, ".db");
  if (extcheck == NULL){
    filepath = malloc(sizeof(usrinput) + sizeof(".db"));
    filepath = usrinput;
    strcat(filepath, ".db");
  }
  else {
    filepath = malloc(sizeof(usrinput));
    filepath = usrinput;
  }

  if (newfile) {

    dbfd = create_file(filepath);
    create_db_header(headerData);
    size_t writeTotal = write(dbfd, &headerData, sizeof(headerData));
    printf("writeTotal: %zu\n", writeTotal);
    if (writeTotal == sizeof(&headerData)){
      printf("struct written successfully\n");
    }
    int headerCheck = validate_db_header(dbfd, headerData);

    if (headerCheck != writeTotal) {
      printf("Header not validated\n");
      printf("headerCheck: %i\nwriteTotal: %zu\n",headerCheck,writeTotal);
      return STATUS_ERROR;
    }

    close(dbfd);
    printf("everything ok!\n");
    return STATUS_SUCCESS;
  }

  printf("Newfile: %d\n", newfile);
  printf("Filepath: %s\n", filepath);

  return 0;
}
