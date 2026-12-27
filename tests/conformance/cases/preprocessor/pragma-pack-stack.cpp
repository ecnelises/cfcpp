/* cf-test
purpose = "A named packing pop removes intervening entries and restores the preceding alignment."
clauses = ["cpp.pragma", "basic.align"]
mode = "constexpr"
*/
#define MINIMUM 1
#pragma pack(push, outer, 2)
struct A { char c; int n; };
#pragma pack(push, inner, MINIMUM)
struct B { char c; int n; };
#pragma pack(push, 4)
struct C { char c; long long n; };
#pragma pack(pop, inner)
struct D { char c; int n; };
#pragma pack(pop, outer)
struct E { char c; int n; };
static_assert(sizeof(A) == 6 && alignof(A) == 2);
static_assert(sizeof(B) == 5 && alignof(B) == 1);
static_assert(sizeof(C) == 12 && alignof(C) == 4);
static_assert(sizeof(D) == 6 && alignof(D) == 2);
static_assert(sizeof(E) == 8 && alignof(E) == 4);
