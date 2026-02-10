// Performs the letter frequency analysis.
#include <assert.h>
#include <stdlib.h>
#include <stddef.h>

#include "freq.h"

// The number of each letter in the alphabet that appeared in a text.
typedef struct frequency {
  int a;
  int b;
  int c;
  int d;
  int e;
  int f;
  int g;
  int h;
  int i;
  int j;
  int k;
  int l;
  int m;
  int n;
  int o;
  int p;
  int q;
  int r;
  int s;
  int t;
  int u;
  int v;
  int w;
  int x;
  int y;
  int z;
} freq_t;

// Allocate a new frequency structure.
freq_t *new_freq() {
  freq_t *ptr = calloc(1, sizeof(freq_t));
  assert(ptr != NULL);
  return ptr;
}

// Free a frequency structure.
void free_freq(freq_t *ptr) {
  assert(ptr != NULL);
  free(ptr);
  return;
}

// Check if the given character is an English alphabet letter,
// and store it into the data structure under the correct, case-sensitive
// assignment if so.
void read_ltr(char ltr, freq_t *data_lower, freq_t *data_upper) {
  assert(data_lower != NULL && data_upper != NULL);

  switch (ltr) {
    case 'a':
      data_lower->a += 1;
      break;
    case 'b':
      data_lower->b += 1;
      break;
    case 'c':
      data_lower->c += 1;
      break;
    case 'd':
      data_lower->d += 1;
    break;
    case 'e':
      data_lower->e += 1;
      break;
    case 'f':
      data_lower->f += 1;
      break;
    case 'g':
      data_lower->g += 1;
      break;
    case 'h':
      data_lower->h += 1;
      break;
    case 'i':
      data_lower->i += 1;
      break;
    case 'j':
      data_lower->j += 1;
      break;
    case 'k':
      data_lower->k += 1;
      break;
    case 'l':
      data_lower->l += 1;
      break;
    case 'm':
      data_lower->m += 1;
      break;
    case 'n':
      data_lower->n += 1;
      break;
    case 'o':
      data_lower->o += 1;
      break;
    case 'p':
      data_lower->p += 1;
      break;
    case 'q':
      data_lower->q += 1;
      break;
    case 'r':
      data_lower->r += 1;
      break;
    case 's':
      data_lower->s += 1;
      break;
    case 't':
      data_lower->t += 1;
      break;
    case 'u':
      data_lower->u += 1;
      break;
    case 'v':
      data_lower->v += 1;
      break;
    case 'w':
      data_lower->w += 1;
      break;
    case 'x':
      data_lower->x += 1;
      break;
    case 'y':
      data_lower->y += 1;
      break;
    case 'z':
      data_lower->z += 1;
      break;
    case 'A':
      data_upper->a += 1;
      break;
    case 'B':
      data_upper->b += 1;
      break;
    case 'C':
      data_upper->c += 1;
      break;
    case 'D':
      data_upper->d += 1;
    break;
    case 'E':
      data_upper->e += 1;
      break;
    case 'F':
      data_upper->f += 1;
      break;
    case 'G':
      data_upper->g += 1;
      break;
    case 'H':
      data_upper->h += 1;
      break;
    case 'I':
      data_upper->i += 1;
      break;
    case 'J':
      data_upper->j += 1;
      break;
    case 'K':
      data_upper->k += 1;
      break;
    case 'L':
      data_upper->l += 1;
      break;
    case 'M':
      data_upper->m += 1;
      break;
    case 'N':
      data_upper->n += 1;
      break;
    case 'O':
      data_upper->o += 1;
      break;
    case 'P':
      data_upper->p += 1;
      break;
    case 'Q':
      data_upper->q += 1;
      break;
    case 'R':
      data_upper->r += 1;
      break;
    case 'S':
      data_upper->s += 1;
      break;
    case 'T':
      data_upper->t += 1;
      break;
    case 'U':
      data_upper->u += 1;
      break;
    case 'V':
      data_upper->v += 1;
      break;
    case 'W':
      data_upper->w += 1;
      break;
    case 'X':
      data_upper->x += 1;
      break;
    case 'Y':
      data_upper->y += 1;
      break;
    case 'Z':
      data_upper->z += 1;
      break;
    default:
      break;
  }

  return;
}

// Return a pointer to the start of the alphabet in the frequency data.
int *ltr_a(freq_t *data) {
  assert(data != NULL);

  return &(data->a);
}
