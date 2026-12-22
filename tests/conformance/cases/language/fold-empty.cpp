/* cf-test
purpose = "Empty unary folds have identities for conjunction, disjunction and comma."
clauses = ["expr.prim.fold","temp.variadic"]
mode = "constexpr"
*/
template<class... Ts> constexpr bool all(Ts... vs) { return (... && vs); }
template<class... Ts> constexpr bool any(Ts... vs) { return (vs || ...); }
template<class... Ts> constexpr int count(Ts... vs) {
    int n = 0;
    ((n += vs), ...);
    return n;
}
static_assert(all() && !any() && count() == 0 && count(1, 2) == 3);
