/* cf-test
purpose = "The member pointer retains reference qualifiers, and an lvalue reference result is assignable."
clauses = ["expr.mptr.oper","dcl.fct"]
mode = "run"
result = 42
*/
struct Box {
    int n;
    int& update() & { return n; }
    int take() && { return n; }
};
int main() {
    Box x{40};
    auto f = &Box::update;
    auto g = &Box::take;
    (x.*f)() += 2;
    return (static_cast<Box&&>(x).*g)();
}
