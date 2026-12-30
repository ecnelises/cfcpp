/* cf-test
purpose = "Permit a block-scope constexpr object with a valid destructor."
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
  constexpr X x{42};
  return x.n;
}
int main() { return get(); }
