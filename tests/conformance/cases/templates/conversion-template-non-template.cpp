/* cf-test
purpose = "Prefer an ordinary conversion for the same result and otherwise deduce from the target"
clauses = ["temp.deduct.conv","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  template <class T> operator T() const { return T(1); }
  operator int() const { return 40; }
};
int main() {
  X x;
  int i = x;
  long k = x;
  short j = x;
  return i + k + j;
}
