/* cf-test
purpose = "Punctuation operator names retain ordinary call syntax."
clauses = ["expr.ref","over.oper"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  int n;
  int operator+(int x) { return n + x; }
};
int main() {
  X x{10};
  return x.operator+(32);
}
