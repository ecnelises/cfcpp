/* cf-test
purpose = "Expand a separate constant expression for each operand of an alignment pack."
clauses = ["dcl.align", "temp.variadic", "expr.alignof"]
mode = "constexpr"
*/
template<class... T> struct Slot { alignas(alignof(T)...) char c; };
static_assert(alignof(Slot<>) == 1);
static_assert(alignof(Slot<double, short, char>) == alignof(double));
