#include "s21_cat.h"

int main(int argc, char **argv) {
  cat_function(argc, argv);
  return 0;
}

int cat_function(int argc, char **argv) {
  if (argc > 1) {
    int option, option_index;
    cat_flags flg;
    flg.bflag = 0, flg.eflag = 0, flg.nflag = 0, flg.sflag = 0, flg.tflag = 0,
    flg.vflag = 0, flg.tflag_GNU = 0, flg.eflag_GNU = 0, flg.other_flag = 0;
    char *short_options = "+benstvTE";
    while ((option = getopt_long(argc, argv, short_options, long_options,
                                 &option_index)) != -1) {
      switch (option) {
        case 'b':
          flg.bflag = flg.nflag = 1;
          break;
        case 'e':
          flg.eflag = flg.vflag = 1;
          break;
        case 'n':
          flg.nflag = 1;
          break;
        case 's':
          flg.sflag = 1;
          break;
        case 't':
          flg.tflag = flg.vflag = 1;
          break;
        case 'v':
          flg.vflag = 1;
          break;
        case 'T':
          flg.tflag_GNU = 1;
          break;
        case 'E':
          flg.eflag_GNU = 1;
          break;
        default:
          flg.other_flag = 1;
          flag_mistake();
          break;
      }
    }
    if (!flg.other_flag) {
      scan_files(argv, argc, optind, flg);
    }
  }
  return 0;
}

void flag_mistake() { printf("usage: cat [-benstv] [file ...]\n"); }

void scan_files(char **argv, int argc, int optind, cat_flags flg) {
  for (int i = optind; i < argc; i++) {
    FILE *file;
    file = fopen(argv[i], "r");
    if (file != NULL) {
      work_with_file(file, flg);
      fclose(file);
    } else {
      fprintf(stderr, "cat: %s: No such file or directory\n", argv[i]);
    }
  }
}

void work_with_file(FILE *file, cat_flags flg) {
  int string_number, ch, prev_ch, empty_string;
  string_number = empty_string = 0;
  prev_ch = '\n';
  while ((ch = getc(file)) != EOF) {
    if (prev_ch == '\n') {
      if (flg.sflag) {
        if (s_flg_work(ch, &empty_string)) {
          continue;
        }
      }
      string_number = n_flg_work(flg, string_number, ch);
    }
    if (ch == '\n') {
      if (flg.eflag || flg.eflag_GNU) {
        putchar('$');
      }
    } else if (ch == '\t') {
      if (flg.tflag || flg.tflag_GNU) {
        putchar('^');
        putchar('I');
        prev_ch = ch;
        continue;
      }
    } else if (flg.vflag) {
      if (ch >= 0 && ch < 32) {
        putchar('^');
        ch = ch + 64;
      } else if (ch == 127) {
        putchar('^');
        putchar('?');
        prev_ch = ch;
        continue;
      } else if (ch >= 128 && ch < 256) {
        putchar('M');
        putchar('-');
        ch = ch - 128;
      }
    }
    putchar(ch);
    prev_ch = ch;
  }
}

int n_flg_work(cat_flags flg, int string_number, int ch) {
  if (flg.nflag && (!flg.bflag || ch != '\n')) {
    (void)fprintf(stdout, "%6d\t", ++string_number);
  } else if ((flg.eflag || flg.eflag_GNU) && ch == '\n' && flg.nflag) {
    (void)fprintf(stdout, "%6s\t", "");
  }
  return string_number;
}

int s_flg_work(int ch, int *empty_string) {
  int rtrn = 0;
  if (ch == '\n') {
    if (*empty_string) rtrn = 1;
    *empty_string = 1;
  } else {
    *empty_string = 0;
  }
  return rtrn;
}
