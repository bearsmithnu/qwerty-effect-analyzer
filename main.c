#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "freq.h"
#include "hand.h"

// Internal helper functions.
void read_analyze(int c_sens, int fd);
void analyze_insens(freq_t *data_lower);
void analyze_sens(freq_t *data_lower, freq_t *data_upper);

// Parse the command line and perform the frequency analysis.
int main(int argc, char **argv) {
  char *input_error = "Usage: ./qwerty [-c, --case, --help] [file]\n";

  // Check that the program has the correct number of arguments.
  if (argc > 3) {
    printf("%s", input_error);
    exit(1);
  }

  // Check for optional arguments, then open the file to be read.
  // Read from stdin if no file is given.
  int c_sens = 0;
  int fd = 0;

  int cur_arg = 1;
  for (cur_arg; cur_arg < argc; cur_arg += 1) {
    switch (*(argv[cur_arg])) {
      // Optional arguments:
      case '-':
        if (strcmp(argv[cur_arg], "-c") == 0 || strcmp(argv[cur_arg], "--case") == 0) {
          c_sens = 1;
          break;
        }
        else if (strcmp(argv[cur_arg], "--help") == 0) {
          printf("Usage:\n./qwerty [OPTIONS] [FILEPATH]\n"
          "  FILEPATH is optional. If provided, it will be interpreted as a relative path.\n"
          "  If not, standard input will be read.\n"
          "  -c, --case\n"
          "    Specifies that the output should also contain information about the uppercase/\n"
          "    lowercase split of the text.\n"
          "  --help\n"
          "    Print this message and exit.\n");
          exit(0);
        }
        else {
          printf("%s", input_error);
          exit(1);
        }

      // Filepath:
      default:
        // If a file has already been opened, this is an invalid argument.
        if (fd != 0) {
          printf("%s", input_error);
          exit(1);
        }
        // Open the file.
        fd = open(argv[cur_arg], O_RDONLY);
        // If the file does not exist or the user does not have read access,
        // print an error message and exit.
        if (fd == -1) {
          perror("Bad file given");
          return 1;
        }
        break;
    }
  }

  read_analyze(c_sens, fd);

  return 0;
}

// Given a boolean value for case-sensitivity and a file open for reading,
// read every letter from the file and analyze it for signs of handedness.
void read_analyze(int c_sens, int fd) {
  assert(c_sens > -1 && c_sens < 2 && fd != -1);

  // Allocate data structures for the lowercase and uppercase letters.
  freq_t *data_lower = new_freq();
   freq_t *data_upper;
   if (c_sens) {
     data_upper = new_freq();
  }
  else {
     // If the program is case-insensitive, use the same buffer for both cases.
    data_upper = data_lower;
  }

  // Read every character in the file and compile the frequency analysis.
  char ltr;
  while (read(fd, &ltr, 1) == 1) {
    read_ltr(ltr, data_lower, data_upper);
  }

  // Close the file.
  assert(close(fd) == 0);

  // Perform the text analysis based on case-sensitivity.
  if (c_sens) {
    analyze_sens(data_lower, data_upper);
  }
  else {
    analyze_insens(data_lower);
  }

  return;
}

void analyze_insens(freq_t *data) {
  // Perform the handedness analysis.
  handed_t *results = new_handed();
  find_handedness(results, data, data);

  // Print the output.
  print_handed(results);

  // Free the results and frequency structures.
  free_handed(results);
  free_freq(data);

  return;
}

void analyze_sens(freq_t *data_lower, freq_t *data_upper) {
  // Perform the cased analysis.
  cased_t *results = new_cased(NULL);
  find_casing(results, data_lower, data_upper);

  // Print the output.
  print_cased(results);

  // Free the results and frequency structures.
  free_cased(results);
  free_freq(data_lower);
  free_freq(data_upper);

  return;

}
