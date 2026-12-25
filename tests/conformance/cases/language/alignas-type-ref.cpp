/* cf-test
purpose = "The alignment of a reference or array type is that of its element or referenced type, even with an unknown outer bound."
clauses = ["dcl.align", "expr.alignof"]
mode = "constexpr"
*/
struct alignas(int[]) Array { char c; };
struct alignas(double&) Reference { char c; };
static_assert(alignof(Array) == alignof(int));
static_assert(alignof(Reference) == alignof(double));
static_assert(alignof(int[]) == alignof(int));
