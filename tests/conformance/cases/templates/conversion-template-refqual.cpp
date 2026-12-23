/* cf-test
purpose = "Choose a ref-qualified specialization using the implicit object argument"
clauses = ["temp.deduct.conv","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  template <class T> operator T() const & { return T(20); }
  template <class T> operator T() && { return T(22); }
};
int main() {
  X x;
  int n = x;
  int m = X{};
  return n + m;
}
