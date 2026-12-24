/* cf-test
purpose = "Preserve writes performed by a constructor."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  int n;
  X() : n(42) {}
};
int main() {
  [[indeterminate]] X x;
  return x.n;
}
