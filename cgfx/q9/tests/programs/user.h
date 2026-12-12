#ifndef MOCK_Q9_USER_H
#define MOCK_Q9_USER_H
#include <stdint.h>
enum { Q9A_I_WRITE, Q9A_I_GETSTT, Q9A_SS_WSIZE, Q9A_SS_GPGROUP, Q9A_SS_MOUSE };
struct result { int64_t value; };
struct q9a_mouse_state { uint32_t connected, x, y, buttons, wheel, window; };
struct result call(unsigned, unsigned, unsigned);
struct result call3(unsigned, unsigned, uintptr_t, unsigned);
struct result call4(unsigned, unsigned, unsigned, uintptr_t, unsigned);
#endif
