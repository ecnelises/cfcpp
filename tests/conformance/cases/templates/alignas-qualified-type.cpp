/* cf-test
purpose = "A qualified-id in an alignment-specifier can also denote a nested type."
clauses = ["dcl.align", "expr.alignof"]
mode = "constexpr"
*/
template<class T> struct Shape { using type = T; };
struct alignas(Shape<double>::type) Block { char c; };
static_assert(alignof(Block) == alignof(double));
