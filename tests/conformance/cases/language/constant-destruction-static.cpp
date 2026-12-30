/* cf-test
purpose = "Permit a valid destructor on a local static constexpr variable."
clauses = ["dcl.constexpr", "expr.const"]
mode = "run"
result = 42
*/
void outside() {}
struct X {
  int n;
  constexpr ~X() {
    if (n != 42)
      outside();
  }
};
int get() {
  static constexpr X x{42};
  return x.n;
}
int main() { return get(); }
