/* cf-test
purpose = "Resetting the active packing does not discard saved packing entries."
clauses = ["cpp.pragma", "basic.align"]
mode = "constexpr"
*/
#pragma pack(2)
#pragma pack(push, 1)
#pragma pack()
struct A { char c; long long n; };
#pragma pack(pop)
struct B { char c; long long n; };
#pragma pack()
static_assert(sizeof(A) == 16 && alignof(A) == 8);
static_assert(sizeof(B) == 10 && alignof(B) == 2);
