#include <stddef.h>

#ifdef _WINT_T
#error wint_t must only be declared on request
#endif
int wint_t;
#undef NULL

void f(void) {
    #define __need_wint_t
    #include <stddef.h>
    #ifdef __need_wint_t
    #error __need_wint_t must be undefined
    #endif
    _Static_assert(__builtin_types_compatible_p(wint_t, __WINT_TYPE__), "");

    #define __need_wint_t
    #include <stddef.h>
    wint_t value = 0;
    (void)value;
}

#ifdef NULL
#error the rest of stddef.h must only be included once
#endif

/** manifest:
syntax
*/
