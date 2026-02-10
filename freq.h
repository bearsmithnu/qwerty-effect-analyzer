
// The number of each letter in the alphabet that appeared in a text.
typedef struct frequency freq_t;

// Allocate a new frequency structure.
freq_t *new_freq();
// Free a frequency structure.
void free_freq(freq_t *ptr);

// Check if the given character is an English alphabet letter,
// and store it into the data structure under the correct, case-sensitive
// assignment if so.
void read_ltr(char ltr, freq_t *data_lower, freq_t *data_upper);

// Return a pointer to the start of the alphabet in the frequency data.
int *ltr_a(freq_t *data);
