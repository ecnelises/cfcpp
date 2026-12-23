/* cf-test
purpose = "The pointer declarator belongs to the conversion-type-id."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  int n;
  operator int *() { return &n; }
};
int main() {
  X x{42};
  return *x.operator int *();
}
