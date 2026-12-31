/* cf-test
purpose = "Preserve a potentially throwing destructor's exception specification."
clauses = ["class.friend", "except.spec"]
mode = "run"
result = 42
*/
int r;
struct A {
  ~A() noexcept(false);
};
using Alias = A;
class B {
  friend Alias::~A() noexcept(false);
  static constexpr int value = 42;
};
A::~A() noexcept(false) { r = B::value; }
int main() {
  {
    A a;
  }
  return r;
}
