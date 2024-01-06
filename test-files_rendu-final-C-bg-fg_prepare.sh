#!/bin/bash

rm -rf ./*

mkdir -p .data

killall -9 sleep-write-repeat 2>/dev/null

cat > .data/util.c <<EOF
#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
long int usleep_factor = -1;
int my_usleep(useconds_t microseconds) {
  if (usleep_factor < 0) {
    char * env_usleep_factor = getenv("USLEEP_FACTOR");
    unsigned long int f;
    if (env_usleep_factor != NULL && sscanf(env_usleep_factor, "%lu", &f) == 1) {
      usleep_factor = f;
    } else {
      usleep_factor = 100;
    }
  }
  useconds_t true_microseconds = (microseconds * usleep_factor + 99) / 100;
  return usleep(true_microseconds);
}
unsigned int my_alarm(unsigned int seconds) {
  if (usleep_factor < 0) {
    char * env_usleep_factor = getenv("USLEEP_FACTOR");
    unsigned long int f;
    if (env_usleep_factor != NULL && sscanf(env_usleep_factor, "%lu", &f) == 1) {
      usleep_factor = f;
    } else {
      usleep_factor = 100;
    }
  }
  unsigned int true_seconds = (seconds * usleep_factor + 99) / 100;
  return alarm(true_seconds);
}
EOF

cat > .data/usleep.c <<EOF
#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int my_usleep(useconds_t microseconds);
int main(int argc, char ** argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: usleep DELAY\n");
    exit(1);
  }
  my_usleep(strtol(argv[1], NULL, 10));
  return 0;
}
EOF
gcc -o usleep .data/usleep.c .data/util.c

cat > .data/sleep-write-repeat.c <<EOF
#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
int my_usleep(useconds_t microseconds);
unsigned int my_alarm(unsigned int seconds);
int main(int argc, char ** argv) {
  unsigned int delay;
  unsigned int reps;
  char * msg;
  if (argc != 4) {
    fprintf(stderr, "Usage: sleep-write-repeat DELAY MESSAGE REPETITIONS\n");
    exit(1);
  }
  if (sscanf(argv[1], "%u", &delay) != 1) {
    fprintf(stderr, "Invalid delay\n");
  }
  if (sscanf(argv[3], "%u", &reps) != 1) {
    fprintf(stderr, "Invalid repetition count\n");
  }
  msg = argv[2];
  for (unsigned int i=0; i < reps; i++) {
    my_usleep(delay);
    printf("%s %u\n", msg, i);
  }
}
EOF
gcc -o sleep-write-repeat .data/sleep-write-repeat.c .data/util.c

cat > .data/suspend-write-repeat.c <<EOF
#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
int my_usleep(useconds_t microseconds);
int main(int argc, char ** argv) {
  unsigned int reps;
  char * msg;
  if (argc != 3) {
    fprintf(stderr, "Usage: suspend-write-repeat MESSAGE REPETITIONS\n");
    exit(1);
  }
  if (sscanf(argv[2], "%u", &reps) != 1) {
    fprintf(stderr, "Invalid repetition count\n");
  }
  msg = argv[1];

  for (unsigned int i=0; i < reps; i++) {
    raise(SIGSTOP);
    my_usleep(50000);
    printf("%s %u\n", msg, i);
  }
}
EOF
gcc -o suspend-write-repeat .data/suspend-write-repeat.c  .data/util.c
