/* cf-test
purpose = "Zero has no effect and weaker requests can accompany a sufficient alignment."
clauses = ["dcl.align", "basic.align"]
mode = "constexpr"
*/
struct alignas(0) alignas(16) alignas(1) S {
    alignas(1) alignas(8) int data;
};
static_assert(alignof(S) == 16 && sizeof(S) == 16);
