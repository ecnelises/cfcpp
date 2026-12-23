/* cf-test
purpose = "Preserve the most derived object in an unqualified inherited call"
clauses = ["dcl.fct","over.match.funcs.general","temp.deduct.call"]
mode = "run"
result = 42
years = [23,26]
*/
struct B {
  int get(this auto &s) { return s.x; }
};
struct S : B {
  int x;
  int g() { return get(); }
};
int main() {
  S s{{}, 42};
  return s.g();
}
