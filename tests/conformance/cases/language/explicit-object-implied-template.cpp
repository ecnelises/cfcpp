/* cf-test
purpose = "Deduce an explicit object from the implied object argument"
clauses = ["dcl.fct","over.match.funcs.general","temp.deduct.call"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int f(this auto &a) { return a.x; }
  int g() { return f(); }
};
int main() {
  S s{42};
  return s.g();
}
