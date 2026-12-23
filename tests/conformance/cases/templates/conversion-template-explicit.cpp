/* cf-test
purpose = "Use an explicit conversion function template in a static cast"
clauses = ["temp.deduct.conv","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  template <class U> explicit operator U() const { return U(42); }
};
int main() { return static_cast<int>(X{}); }
