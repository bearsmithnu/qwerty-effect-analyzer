// Handles the analysis of frequency structs.
#include <assert.h>
#include <stdlib.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "freq.h"

// Basic information on letter frequency and handedness in the text.
typedef struct handedness {
  // The total number of English letters in the text.
  // Notice that this structure does not support texts containing over INT_MAX letters.
  int total_ltrs;
  // Relative frequencies of each alphabet letter in the text. Case-insensitive.
  // Represent a percentage accurate to the hundredths, so 10000 == 100.00%.
  short a_pct;
  short b_pct;
  short c_pct;
  short d_pct;
  short e_pct;
  short f_pct;
  short g_pct;
  short h_pct;
  short i_pct;
  short j_pct;
  short k_pct;
  short l_pct;
  short m_pct;
  short n_pct;
  short o_pct;
  short p_pct;
  short q_pct;
  short r_pct;
  short s_pct;
  short t_pct;
  short u_pct;
  short v_pct;
  short w_pct;
  short x_pct;
  short y_pct;
  short z_pct;
  // Percentage of typing done with left-handed keys on various keyboard layouts.
  short left_qwerty;
  short left_dvorak;
  short left_workman;
  short left_colemak;
  short left_alph;
} handed_t;


// Adds case difference analysis to a handedness struct.
typedef struct casing {
  // Percentage of typing done in uppercase.
  short upper_pct;
  // Relative frequency of each uppercase alphabet letter in the text.
  // Can be subtracted from the case-insensitive frequency to find the
  // lowercase data.
  // Represent a percentage accurate to the hundredths, so 10000 == 100.00%.
  short a_pct;
  short b_pct;
  short c_pct;
  short d_pct;
  short e_pct;
  short f_pct;
  short g_pct;
  short h_pct;
  short i_pct;
  short j_pct;
  short k_pct;
  short l_pct;
  short m_pct;
  short n_pct;
  short o_pct;
  short p_pct;
  short q_pct;
  short r_pct;
  short s_pct;
  short t_pct;
  short u_pct;
  short v_pct;
  short w_pct;
  short x_pct;
  short y_pct;
  short z_pct;
  // Percentage of uppercase typing done with left-handed keys on
  // various keyboard layouts.
  short left_qwerty;
  short left_dvorak;
  short left_workman;
  short left_colemak;
  short left_alph;
  // Handedness analysis performed on the same dataset.
  handed_t *handedness;
} cased_t;


// Prototypes for helper functions.
void print_freqs_insens(handed_t *data);
void print_key_split(short split_left, char *layout);


// Allocate and return a handed_t pointer on the heap.
handed_t *new_handed() {
  handed_t *ptr = calloc(1, sizeof(handed_t));
  assert(ptr != NULL);
  return ptr;
}

// Free the given handed_t struct.
void free_handed(handed_t *ptr) {
  assert(ptr != NULL);
  free(ptr);
  return;
}

// Analyze the given letter frequency data to fill the handedness struct.
void find_handedness(handed_t *results, freq_t *data_lower, freq_t *data_upper) {

  // Count all the letters in the text.
  int total_text = 0;
  int total_ltrs[26];
  int *low_ltrs = ltr_a(data_lower);
  int *up_ltrs = ltr_a(data_upper);
  // For each letter:
  for (int cur_ltr = 0; cur_ltr < 26; cur_ltr += 1) {
    // Find how many of this letter occur in the text, case-insensitive.
    int cur_count = low_ltrs[cur_ltr] + up_ltrs[cur_ltr];

    // Add it to the list of letters, then the total length of the text.
    total_ltrs[cur_ltr] = cur_count;
    // Make sure the length of the text will not cause integer overflow.
    assert(INT_MAX - total_text >= cur_count);
    total_text += cur_count;
  }
  results->total_ltrs = total_text;

  // Find the percentage frequency of each letter using this sum.
  short *pct = &(results->a_pct);
  // For each letter:
  for (int cur_ltr = 0; cur_ltr < 26; cur_ltr += 1) {
    // Divide the occurrences of this letter (* 10000) by the length of the text to get
    // the letter's percentage frequency to an accuracy of two decimals. (100.00% = 10000)
    long longform = total_ltrs[cur_ltr] * 10000;
    long percent = longform / total_text;
    assert(percent < SHRT_MAX);
    pct[cur_ltr] = (short) percent;
  }

  // Find the total percentage of typing done on QWERTY's leftside keys.
  results->left_qwerty = results->q_pct + results->w_pct + results->e_pct +
    results->r_pct + results->t_pct + results->a_pct + results->s_pct +
    results->d_pct + results->f_pct + results->g_pct + results->z_pct +
    results->x_pct + results->c_pct + results->v_pct + results->b_pct;

  // Find the total percentage of typing done on Dvorak's leftside keys.
  results->left_dvorak = results->p_pct + results->y_pct + results->a_pct +
    results->o_pct + results->e_pct + results->u_pct + results->i_pct +
    results->q_pct + results->j_pct + results->k_pct + results->x_pct;

  // Find the total percentage of typing done on Workman's leftside keys.
  results->left_workman = results->q_pct + results->d_pct + results->r_pct +
    results->w_pct + results->b_pct + results->a_pct + results->s_pct +
    results->h_pct + results->t_pct + results->g_pct + results->z_pct +
    results->x_pct + results->m_pct + results->c_pct + results->v_pct;

  // Find the total percentage of typing done on Colemak's leftside keys.
  results->left_colemak = results->q_pct + results->w_pct + results->f_pct +
    results->p_pct + results->g_pct + results->a_pct + results->r_pct +
    results->s_pct + results->t_pct + results->d_pct + results->z_pct +
    results->x_pct + results->c_pct + results->v_pct + results->b_pct;

  // Find the total percentage of typing done on alphabetically leftside keys.
  results->left_alph = results->a_pct + results->b_pct + results->c_pct +
    results->d_pct + results->e_pct + results->k_pct + results->l_pct +
    results->m_pct + results->n_pct + results->o_pct + results->t_pct +
    results->u_pct + results->v_pct + results->w_pct + results->x_pct;

  return;
}


// Allocate and return a cased_t pointer, initializing its handedness
// field with the given handed_t if not null.
cased_t *new_cased(handed_t *handed) {
  cased_t *ptr = calloc(1, sizeof(cased_t));
  assert(ptr != NULL);
  return ptr;
}

// Free the given cased_t struct and all its data.
void free_cased(cased_t *ptr) {
  assert(ptr != NULL && ptr->handedness != NULL);
  free_handed(ptr->handedness);
  free(ptr);
  return;
}

// Add case specification to the given letter data.
void find_casing(cased_t *results, freq_t *data_lower, freq_t *data_upper) {

  // If the handed_t pointer in the results struct is null, allocate it and
  // perform the initial analysis.
  if (results->handedness == NULL) {
    handed_t *handed = new_handed();
    assert(handed != NULL);
    find_handedness(handed, data_lower, data_upper);
    results->handedness = handed;
  }

  // Count the total number of uppercase letters in the text.
  long total_upper = 0;
  int *ltrs = ltr_a(data_upper);
  for (int cur_ltr = 0; cur_ltr < 26; cur_ltr += 1) {
    total_upper += (long) ltrs[cur_ltr];
  }

  // Calculate what portion of the text is in uppercase, using the same percentage
  // representation as that in find_handedness.
  assert(LONG_MAX / total_upper >= 10000);
  long upper_pct = total_upper * 10000 / results->handedness->total_ltrs;
  assert(upper_pct < SHRT_MAX);
  results->upper_pct = (short) upper_pct;

  // Calculate what portion of the text each uppercase letter comprises.
  short *pct = &(results->a_pct);
  int *upper = ltr_a(data_upper);
  // For each alphabet letter:
  for (int cur_ltr = 0; cur_ltr < 26; cur_ltr += 1) {
    // Multiply its uppercase occurrences by 10,000, then divide them by the
    // total length of the text.
    long longform = upper[cur_ltr] * 10000;
    long percent = longform / results->handedness->total_ltrs;
    assert(percent < SHRT_MAX);
    // Add the result to the data structure.
    pct[cur_ltr] = (short) percent;
  }

  // Find the percentage of uppercase typing done on QWERTY's leftside keys.
  results->left_qwerty = results->q_pct + results->w_pct + results->e_pct +
    results->r_pct + results->t_pct + results->a_pct + results->s_pct +
    results->d_pct + results->f_pct + results->g_pct + results->z_pct +
    results->x_pct + results->c_pct + results->v_pct + results->b_pct;

  // Find the percentage of uppercase typing done on Dvorak's leftside keys.
  results->left_dvorak = results->p_pct + results->y_pct + results->a_pct +
    results->o_pct + results->e_pct + results->u_pct + results->i_pct +
    results->q_pct + results->j_pct + results->k_pct + results->x_pct;

  // Find the percentage of uppercase typing done on Workman's leftside keys.
  results->left_workman = results->q_pct + results->d_pct + results->r_pct +
    results->w_pct + results->b_pct + results->a_pct + results->s_pct +
    results->h_pct + results->t_pct + results->g_pct + results->z_pct +
    results->x_pct + results->m_pct + results->c_pct + results->v_pct;

  // Find the percentage of uppercase typing done on Colemak's leftside keys.
  results->left_colemak = results->q_pct + results->w_pct + results->f_pct +
    results->p_pct + results->g_pct + results->a_pct + results->r_pct +
    results->s_pct + results->t_pct + results->d_pct + results->z_pct +
    results->x_pct + results->c_pct + results->v_pct + results->b_pct;

  // Find the percentage of uppercase typing done on alphabetically leftside keys.
  results->left_alph = results->a_pct + results->b_pct + results->c_pct +
    results->d_pct + results->e_pct + results->k_pct + results->l_pct +
    results->m_pct + results->n_pct + results->o_pct + results->t_pct +
    results->u_pct + results->v_pct + results->w_pct + results->x_pct;

  return;
}

// Format and print the results of a handedness analysis.
void print_handed(handed_t *data) {

  char *spacer = "------------------------------------------------------------";

  printf("{\nYour text contained %d English alphabet letters in total.\n",  data->total_ltrs);
  printf("%s\n", spacer);

  printf("Letter frequencies:\n\n"
         "   Your text     All English texts\n\n");
  print_freqs_insens(data);
  printf("%s\n", spacer);

  printf("Keyboard splits:\n\n");

  printf("                   QWERTY\n");
  print_key_split(data->left_qwerty, "qwertyuiopasdfghjkl;zxcvbnm,./");
  printf("                   Dvorak\n");
  print_key_split(data->left_dvorak, "',.pyfgcrlaoeuidhtns;qjkxbmwvz");
  printf("                   Colemak\n");
  print_key_split(data->left_colemak, "qwfpgjluy;arstdhneiozxcvbkm,./");
  printf("                   Workman\n");
  print_key_split(data->left_workman, "qdrwbjfup;ashtgyneoizxmcvkl,./");
  printf("                Alphabetical\n");
  print_key_split(data->left_alph, "abcdefghijklmnopqrs;tuvwxyz,./");
  printf("}\n");

  return;
}

// Helper function to format and print the frequency list.
void print_freqs_insens(handed_t *data) {

  // The formatted frequencies list.
  char *freq_list = malloc(650); // Its size should be about 624 characters.
  assert(freq_list != NULL);
  freq_list[0] = '\0';

  // The standard frequencies of the English language
  short standard_pct[26] = {820, 150, 280, 430, 1270, 220, 200, 610, 700, 16,
  77, 400, 240, 670, 750, 190, 12, 600, 630, 910, 280, 98, 240, 15, 200, 7};

  // Write each letter and its frequencies into the list.
  char *fmt = " %c:   %02d.%02d%%     %02d.%02d%%\n";
  char list_entry[40];
  char letter;
  short *text_pct = &(data->a_pct);
  // For every alphabet letter:
  for (int idx = 0; idx < 26; idx += 1) {
    // Get the according character.
    letter = 97 + idx;
    // Format the character and its textual and standard frequencies.
    snprintf(list_entry, sizeof(list_entry), fmt,
    letter, (text_pct[idx] / 100), (text_pct[idx] % 100),
    standard_pct[idx] / 100, standard_pct[idx] % 100);
    // Write them into the list.
    strncat(freq_list, list_entry, sizeof(list_entry));
  }

  // Print the list.
  printf("%s\n", freq_list);

  free(freq_list);
  return;
}

// Format and print the given keyboard percentage split, followed by a visual
// representation of its key layout (all three letter rows, 10 wide, each beginning at
// their first letter key).
void print_key_split(short split_left, char *layout) {

  printf("         %02d.%02d%%            %02d.%02d%%\n",
  (split_left / 100), (split_left % 100),
  ((10000 - split_left) / 100), ((10000 - split_left) % 100));
  printf("     %c  %c  %c  %c  %c      %c  %c  %c  %c  %c\n"
         "      %c  %c  %c  %c  %c      %c  %c  %c  %c  %c\n"
         "        %c  %c  %c  %c  %c      %c  %c  %c  %c  %c\n\n",
         layout[0], layout[1], layout[2], layout[3], layout[4], layout[5],
         layout[6], layout[7], layout[8], layout[9], layout[10], layout[11],
         layout[12], layout[13], layout[14], layout[15], layout[16], layout[17],
         layout[18], layout[19], layout[20], layout[21], layout[22], layout[23],
         layout[24], layout[25], layout[26], layout[27], layout[28], layout[29]);

  return;
}

void print_cased(cased_t *data) {
  // TODO
	printf("IMPLEMENT ME\n");

  return;
}


