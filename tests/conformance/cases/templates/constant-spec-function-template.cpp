/* cf-test
purpose = "The same template yields different exception specifications for zero and one."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
template<int I> void f() noexcept(I) {}
int main() { return noexcept(f<1>()) && !noexcept(f<0>()) ? 42 : 1; }
