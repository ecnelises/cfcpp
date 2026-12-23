/* cf-test
purpose = "Supply the implied object argument for a qualified member call"
clauses = ["dcl.fct","over.match.funcs.general"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int f(this S &a) { return a.x; }
  int g() { return S::f(); }
};
int main() {
  S s{42};
  return s.g();
}
