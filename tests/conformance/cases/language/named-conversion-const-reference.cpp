/* cf-test
purpose = "Name the exact cv-qualified reference in a conversion-type-id."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  int n;
  operator const int &() const { return n; }
};
int main() {
  X x{42};
  return x.operator const int &();
}
