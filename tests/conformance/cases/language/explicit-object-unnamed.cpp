/* cf-test
purpose = "Omit the object name and use a default non-object argument"
clauses = ["dcl.fct","dcl.fct.default"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int f(this S &, int x = 42) { return x; }
};
int main() {
  S s;
  return s.f();
}
