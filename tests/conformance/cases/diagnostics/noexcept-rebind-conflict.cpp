/* cf-test
purpose = "Reject different dependent exception conditions even after evaluating the first declaration."
clauses = ["except.spec", "temp.inst", "temp.over.link"]
mode = "diagnose"
code = "E.except.spec"
*/
template<class T> int f(T) noexcept(sizeof(T) > 1);
static_assert(noexcept(f(42)));
template<class U> int f(U x) noexcept(sizeof(U) < 2) { // cf-fail
  return x;
}
int main() { return f(42); }
