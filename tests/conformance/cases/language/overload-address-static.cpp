/* cf-test
purpose = "Overloaded static class members can initialize ordinary function pointers"
clauses = ["over.over"]
mode = "run"
result = 42
*/
struct A {
  static int f(int n) { return n; }
  static int f(bool) { return 0; }
};
int main() {
  int (*p)(int) = &A::f;
  return p(42);
}
