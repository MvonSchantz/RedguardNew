#ifndef HOOKS_H
#define HOOKS_H

#ifdef __cplusplus
extern "C" {
#endif


#include "object.h"

// Address: 0x00081AD2
intptr_t headerhook(ObjectRecord *pvObject);

#ifdef __cplusplus
}
#endif

#endif
