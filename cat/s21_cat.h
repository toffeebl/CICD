#ifndef SRC_CAT_S21_CAT_H_
#define SRC_CAT_S21_CAT_H_

#include <getopt.h>
#include <stdio.h>

typedef struct cat_flags {
  int bflag;
  int eflag;
  int nflag;
  int sflag;
  int tflag;
  int vflag;
  int tflag_GNU;
  int eflag_GNU;
  int other_flag;
} cat_flags;

const struct option long_options[] = {
    {"number-nonblank", no_argument, NULL, 'b'},
    {"number", no_argument, NULL, 'n'},
    {"squeeze-blank", no_argument, NULL, 's'},
    {NULL, 0, NULL, 0}};

int cat_function(int argc, char **argv);
void work_with_file(FILE *file, cat_flags flg);
int bflag(FILE *file);
void flag_mistake();
void scan_files(char **argv, int argc, int optind, cat_flags flg);
int n_flg_work(cat_flags flg, int string_number, int ch);
int s_flg_work(int ch, int *empty_string);

#endif  // SRC_CAT_S21_CAT_H_