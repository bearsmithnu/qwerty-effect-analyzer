// Handles the analysis on frequency structs.
// Any wrapper structures and corresponding functions to perform
// further analysis will be added here.


// Data structures:

// Basic information on letter frequency and handedness in the text.
typedef struct handedness handed_t;

// Adds case difference analysis to a handedness struct.
typedef struct casing cased_t;


// Handedness creation and analysis:

// Allocate and return a handed_t pointer on the heap.
handed_t *new_handed();

// Free the given handed_t struct.
void free_handed(handed_t *ptr);

// Analyze the given letter frequency data to fill the handedness struct.
void find_handedness(handed_t *results, freq_t *data_lower, freq_t *data_upper);


// Casing creation and analysis:

// Allocate and return a cased_t pointer, initializing its handedness
// field with the given handed_t if not null.
cased_t *new_cased(handed_t *handed);

// Free the given cased_t struct and all its data.
void free_cased(cased_t *ptr);

// Add case specification to the given letter data.
void find_casing(cased_t *results, freq_t *data_lower, freq_t *data_upper);


// Data display:

// Format and print the results of handedness analyses, without or with regarding case.
void print_handed(handed_t *data);
void print_cased(cased_t *data);

