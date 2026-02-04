#ifndef CHOICES__H
#define CHOICES__H

#ifdef __cplusplus
extern "C" {
#endif

#include "list.h"

// For now, Choices are an alais to List
typedef LinkedList Choices;

// Create a new list of choices
API Choices *create_choices();
// Add a new choice to the list
API int choices_add(Choices *choices, const char *choice);
// Return the current number of choices in the list
API int choices_get_count(Choices *choices);
// Return the choice at the given index if exists, NULL otherwise
API const char *choices_get(Choices *choices, int index);
// Liberate ressources allocated to the current list of choice
API void choices_dispose(Choices *choices);

#ifdef __cplusplus
}
#endif

#endif  // !CHOICES__H
