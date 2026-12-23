/* cf-test
purpose = "Exclude a const rvalue object reference for an lvalue"
clauses = ["dcl.fct","over.ics.rank"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int f(this const S &) { return 42; }
  int f(this const S &&) { return 0; }
};
int main() {
  S a;
  return a.f();
}
