/* cf-test
purpose = "Resolve the source function against the sole converting constructor."
clauses = ["over.match.copy", "over.over"]
mode = "run"
result = 42
*/
struct C {
  C(int (*p)(int)) : n(p(41)) {}
  int n;
};
int f(int n) { return n + 1; }
void f();
int main() {
  C c = f;
  return c.n;
}
