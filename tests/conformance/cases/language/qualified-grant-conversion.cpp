/* cf-test
purpose = "Grant access to a scalar conversion function."
clauses = ["class.conv.fct", "class.friend"]
mode = "run"
result = 42
*/
int r;
struct A {
  operator int() const;
};
class B {
  friend A::operator int() const;
  static constexpr int value = 42;
};
A::operator int() const { return B::value; }
int main() {
  r = A{};
  return r;
}
