/* cf-test
purpose = "Expanding a parameter pack into another call preserves the argument order."
clauses = ["temp.variadic","expr.prim.fold"]
mode = "constexpr"
*/
template<class... T> constexpr int first(T... xs) { return (... - xs); }
template<class... T> constexpr int again(T... xs) { return first(xs...); }
static_assert(again(50, 2, 6) == 42);
