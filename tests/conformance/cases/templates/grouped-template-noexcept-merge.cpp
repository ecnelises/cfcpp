/* cf-test
purpose = "Compare dependent exception specifications after parameter renaming."
clauses = ["temp.fct", "except.spec"]
mode = "run"
result = 42
*/
template<class T> T(f)(T x) noexcept(noexcept(x + 1));
template<class U> U f(U y) noexcept(noexcept(y + 1)) { return y + 1; }
int main() { return f(41); }
