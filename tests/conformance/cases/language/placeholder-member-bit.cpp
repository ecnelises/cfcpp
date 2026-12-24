/* cf-test
purpose = "Decompose distinct named bit-fields."
clauses = ["basic.scope.scope", "class.bit", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  unsigned _ : 4, _ : 4;
};
int main() {
  X x{6, 7};
  auto &[a, b] = x;
  return a * b;
}
