/* cf-test
purpose = "An empty unary addition fold has no specified identity."
clauses = ["expr.prim.fold","temp.variadic"]
mode = "diagnose"
code = "E.template.fold"
*/
template<class... T> constexpr int sum(T... xs) {
    return (... + xs); // cf-fail
}
constexpr int bad = sum();
