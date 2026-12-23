/* cf-test
purpose = "An identical nonthrowing specification survives redeclaration."
clauses = ["temp.over.link","temp.param"]
mode = "run"
result = 42
hosted = false
*/
template <class T> T f(T) noexcept;
template <class X> X f(X v) noexcept { return v; }
int main() { return noexcept(f(42)) ? f(42) : 0; }
