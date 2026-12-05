#ifndef LOAD_SWITCH_H
#define LOAD_SWITCH_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

int load_switch_init(void);
int load_switch_set_m2(bool enabled);
bool load_switch_get_m2(void);

#ifdef __cplusplus
}
#endif

#endif /* LOAD_SWITCH_H */
