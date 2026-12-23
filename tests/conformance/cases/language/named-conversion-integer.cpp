/* cf-test
purpose = "Parse the call parentheses separately from the conversion-type-id."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  operator int() const { return 42; }
};
int main() {
  X x;
  return x.operator int();
}
