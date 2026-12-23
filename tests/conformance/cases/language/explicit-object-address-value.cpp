/* cf-test
purpose = "Call through a deduced pointer with the object as the first argument"
clauses = ["dcl.fct","over.over"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int f(this S s, int n) { return s.x + n; }
};
int main() {
  auto p = &S::f;
  return p(S{40}, 2);
}
