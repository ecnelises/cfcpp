/* cf-test
purpose = "Combine named conversions from a function template and a non-template overload."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  template <class T> operator T() const { return T(42); }
  operator long() const { return 7; }
};
int main() {
  X x;
  return x.operator long() == 7 ? x.operator int() : 1;
}
