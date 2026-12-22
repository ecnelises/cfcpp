/* cf-test
purpose = "Lookup of a qualified overloaded function uses the named namespace"
clauses = ["over.over"]
mode = "run"
result = 42
*/
namespace A {
int f(int n) { return n; }
int f(bool) { return 0; }
} // namespace A
int main() {
  int (*p)(int) = &A::f;
  return p(42);
}
