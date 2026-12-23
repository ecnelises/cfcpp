/* cf-test
purpose = "Permit unqualified use of a data member as a decltype operand"
clauses = ["dcl.fct","expr.prim.id.general","dcl.type.decltype"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int get(this const auto &s) {
    decltype(x) y = 42;
    return y;
  }
};
int main() {
  S a;
  return a.get();
}
