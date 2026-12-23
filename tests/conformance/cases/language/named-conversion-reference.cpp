/* cf-test
purpose = "A named reference conversion preserves the original object identity."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  int value;
  operator int &() { return value; }
};
int main() {
  X x{1};
  x.operator int &() = 42;
  return x.value;
}
