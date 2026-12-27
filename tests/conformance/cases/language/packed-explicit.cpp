/* cf-test
purpose = "Member and class alignment requests are preserved under reduced packing."
clauses = ["dcl.align", "basic.align", "cpp.pragma"]
mode = "constexpr"
*/
#include <cstddef>
struct alignas(16) Block { char a; };
struct Wide { alignas(8) int number; };
struct Same { alignas(4) int number; };
#pragma pack(push, 1)
struct Direct { char tag; alignas(8) int n; };
struct alignas(8) Whole { char tag; int n; };
struct Outer { char tag; Block blocks[2]; };
struct Wrap { char tag; Wide inner; };
struct Word { char tag; Same inner; };
#pragma pack(pop)
static_assert(offsetof(Direct, n) == 8 && sizeof(Direct) == 16);
static_assert(offsetof(Whole, n) == 1 && sizeof(Whole) == 8);
static_assert(offsetof(Outer, blocks) == 16 && alignof(Outer) == 16);
static_assert(offsetof(Wrap, inner) == 8 && sizeof(Wrap) == 16);
static_assert(offsetof(Word, inner) == 4 && sizeof(Word) == 8);
