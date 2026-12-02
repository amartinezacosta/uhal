#ifndef UHAL_ASSERT_H_
#define UHAL_ASSERT_H_

#include <stddef.h>

#ifdef DEBUG
void uhal_assert_hook(const char *file, int line);

#define UHAL_ASSERT(cond)   \
  do {                      \
    if(!(cond))             \
    {                       \
      uhal_assert_hook(     \
        __FILE__,           \
        __LINE__);          \
    }                       \
  }while(0)
#else
#define UHAL_ASSERT(cond) ((void)0)
#endif

#endif