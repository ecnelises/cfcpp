/* cf-test
purpose = "The empty argument pack in a binary fold yields the initializer."
clauses = ["expr.prim.fold","temp.variadic"]
mode = "constexpr"
*/
template<class... Ts> constexpr int sum(Ts... xs) {
    return (0 + ... + xs);
}
static_assert(sum() == 0);
static_assert(sum(11, 13, 18) == 42);
