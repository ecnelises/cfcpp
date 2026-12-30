/* cf-test
purpose = "Match a fixed non-throwing specification."
clauses = ["temp.deduct.type", "except.spec"]
mode = "run"
result = 42
*/
int f(int n) noexcept { return n + 1; }
void f();
template<class T> int g(T (*p)(T) noexcept) { return p(41); }
int main() { return g(f); }
