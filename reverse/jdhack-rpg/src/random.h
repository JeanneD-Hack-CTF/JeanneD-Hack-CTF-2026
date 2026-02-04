#ifndef RANDOM__H
#define RANDOM__H

#ifdef __cplusplus
extern "C" {
#endif

#include "api.h"

API short d20(void);
API short d10(void);
API short d6(void);
API short d4(void);
API short flip(void);

#ifdef __cplusplus
}
#endif

#endif  // !RANDOM__H
