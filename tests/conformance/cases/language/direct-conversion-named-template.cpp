/* cf-test
purpose = "Deduce a conversion function template from the named target."
clauses = ["class.conv.fct","temp.deduct.conv"]
mode = "run"
result = 42
hosted = false
*/
struct Source {
  template <class T> operator T() const { return T(42); }
};
int main() {
  Source s;
  return s.operator int();
}
