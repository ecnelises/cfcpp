/* cf-test
purpose = "Grant access to a virtual destructor declared outside the current namespace."
clauses = ["class.friend", "class.dtor"]
mode = "run"
result = 42
*/
int r;
namespace N {
struct A {
  virtual ~A();
};
} // namespace N
class B {
  friend N::A::~A();
  static constexpr int value = 42;
};
namespace N {
A::~A() { r = B::value; }
} // namespace N
using N::A;
int main() {
  {
    A a;
  }
  return r;
}
