/* cf-test
purpose = "A functional cast and a parenthesized comma expression are valid integral alignment expressions."
clauses = ["dcl.align", "expr.type.conv"]
mode = "constexpr"
*/
struct alignas(int(8)) A { char c; };
struct alignas((0, 4)) B { char c; };
static_assert(alignof(A) == 8 && alignof(B) == 4);
