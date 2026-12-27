struct S { int a; };
typedef struct S S1 __attribute__((aligned(1)));
typedef S1 S1b;
union U { int a; };
typedef union U U2 __attribute__((aligned(2)));

struct A { char c; S1 s; char d; };
struct B { char c; S1b s[2]; };
struct C { char c; U2 u; };
struct D { char c; __typeof__(S1) s; };
_Static_assert(sizeof(struct A) == 6 && _Alignof(struct A) == 1, "");
_Static_assert(sizeof(struct B) == 9, "");
_Static_assert(sizeof(struct C) == 6 && _Alignof(struct C) == 2, "");
_Static_assert(sizeof(struct D) == 5, "");

// The attribute cannot lower the alignment of the record that it defines.
struct __attribute__((aligned(1))) T { int a; };
struct E { char c; struct T t; };
_Static_assert(sizeof(struct E) == 8 && _Alignof(struct T) == 4, "");

// Qualifiers do not change the alignment.
typedef int I16 __attribute__((aligned(16)));
typedef int I1 __attribute__((aligned(1)));
typedef const I16 CI16;
struct F { char c; const I16 i; volatile I1 j; };
_Static_assert(_Alignof(const I16) == 16 && _Alignof(CI16) == 16 && _Alignof(volatile I1) == 1, "");
_Static_assert(__builtin_offsetof(struct F, i) == 16 && __builtin_offsetof(struct F, j) == 20, "");
struct G { char c; const S1 s; };
_Static_assert(sizeof(struct G) == 5, "");

/** manifest:
syntax
args = --target=x86_64-linux-gnu
*/
