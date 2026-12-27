struct S {
    int x;
    int a[2];
    int *p;
    const int c;
    struct {
        int y;
    };
    struct {
        int b[2][2];
    } in[2];
};
typedef const struct S CS;

#define IS(expr, T) _Static_assert(_Generic((expr), T: 1, default: 0), #expr)

void types(struct S *m, const struct S *s, CS *t, volatile struct S *v, const volatile struct S cv) {
    IS(&m->x, int *);
    IS(m->a, int *);
    IS(&m->c, const int *);
    IS(&s->x, const int *);
    IS(s->a, const int *);
    IS(&s->a[1], const int *);
    IS(&s->p, int *const *);
    IS(s->p, int *);
    IS(&s->y, const int *);
    IS(s->in[1].b[1], const int *);
    IS(&t->x, const int *);
    IS((*t).a, const int *);
    IS(&v->x, volatile int *);
    IS(v->a, volatile int *);
    IS(&cv.x, const volatile int *);
    IS(cv.in[0].b[0], const volatile int *);
    IS(&(*s).x, const int *);
    IS(&*s, const struct S *);
    *s->p = 1;
}

// The qualifiers of an array are those of its elements.
struct M {
    int b[2][3];
};
typedef int A[2][3];
extern const A array;
void arrays(const struct M *m) {
    const int (*row)[3] = m->b;
    row = &m->b[0];
    row = array;
    IS(m->b, const int (*)[3]);
    int (*mut)[3] = m->b;
    m->b[1][2] = 1;
}

void assign(const struct S *s) {
    int *x = &s->x;
    int *a = s->a;
    s->x = 1;
    s->a[0] = 1;
    s->y++;
}

/** manifest:
syntax

member qualifiers.c:50:21: warning: initializing 'int (*)[3]' from incompatible type 'const int [2][3]' discards qualifiers [-Wincompatible-pointer-types-discards-qualifiers]
member qualifiers.c:51:16: error: cannot assign to variable 'm' with const-qualified type 'const struct M *'
member qualifiers.c:45:29: note: variable 'm' declared const here
member qualifiers.c:55:14: warning: initializing 'int *' from incompatible type 'const int *' discards qualifiers [-Wincompatible-pointer-types-discards-qualifiers]
member qualifiers.c:56:14: warning: initializing 'int *' from incompatible type 'const int [2]' discards qualifiers [-Wincompatible-pointer-types-discards-qualifiers]
member qualifiers.c:57:10: error: cannot assign to variable 's' with const-qualified type 'const struct S *'
member qualifiers.c:54:29: note: variable 's' declared const here
member qualifiers.c:58:13: error: cannot assign to variable 's' with const-qualified type 'const struct S *'
member qualifiers.c:54:29: note: variable 's' declared const here
member qualifiers.c:59:9: error: expression is not assignable
*/
