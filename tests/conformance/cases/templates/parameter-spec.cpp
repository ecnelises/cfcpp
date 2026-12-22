/* cf-test
purpose = "Function parameters are in scope inside a conditional exception specification and a trailing return type."
clauses = ["basic.scope.param","except.spec","dcl.fct"]
mode = "run"
result = 42
*/
struct A {
    constexpr int eval() const noexcept { return 42; }
};
template<class T>
constexpr auto eval(const T& obj) noexcept(noexcept(obj.eval())) -> decltype(obj.eval()) {
    return obj.eval();
}
int main() {
    A a;
    static_assert(noexcept(eval(a)));
    return eval(a);
}
