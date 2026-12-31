/* cf-test
purpose = "Read a private constant when destroying a local object."
clauses = ["class.friend", "class.dtor"]
mode = "run"
result = 42
*/
int r;
struct A {
  ~A();
};
class B {
  friend A::~A();
  static constexpr int value = 42;
};
A::~A() { r = B::value; }
int main() {
  {
    A a;
  }
  return r;
}
