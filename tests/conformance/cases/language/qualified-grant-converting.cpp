/* cf-test
purpose = "Let a constructor declared in another namespace use the grant."
clauses = ["class.friend", "class.ctor"]
mode = "run"
result = 42
*/
int r;
namespace N {
struct A {
  A(int);
};
} // namespace N
class B {
  friend N::A::A(int);
  static constexpr int value = 42;
};
namespace N {
A::A(int x) { r = B::value + x; }
} // namespace N
using N::A;
int main() {
  A a(0);
  return r;
}
