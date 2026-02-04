
#include "choices.h"

// Create a new list of choices
Choices *create_choices() { return create_list(); }

// Add a new choice to the list
int choices_add(Choices *choices, const char *choice) {
  if (choices == NULL || choice == NULL) {
    return -1;
  }
  list_add(choices, (void *)choice);
  return 0;
}

// Return the current number of choices in the list
int choices_get_count(Choices *choices) { return list_length(choices); }
// Return the choice at the given index if exists, NULL otherwise
const char *choices_get(Choices *choices, int index) {
  return list_get(choices, index);
}
// Liberate ressources allocated to the current list of choice
void choices_dispose(Choices *choices) { list_dispose(choices); }
