/* cf-test
purpose = "Pack indexing selects the expression with the specified zero-based index."
clauses = ["expr.prim.pack.index"]
mode = "constexpr"
years = [26]
*/
template<class... T> constexpr auto second(T... args) {
    return args...[1];
}
static_assert(second(1, 42, 3) == 42);
