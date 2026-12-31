/* cf-test
purpose = "Select the copy constructor with a const reference parameter."
clauses = ["class.friend", "class.copy.ctor"]
mode = "run"
result = 42
*/
int r;
struct A {
  A() = default;
  A(const A &);
};
class B {
  friend A::A(const A &);
  static constexpr int value = 42;
};
A::A(const A &) { r = B::value; }
int main() {
  A a;
  A b(a);
  return r;
}
