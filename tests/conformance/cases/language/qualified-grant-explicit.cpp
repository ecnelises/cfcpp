/* cf-test
purpose = "Name an explicit conversion with const and lvalue qualifiers."
clauses = ["class.conv.fct", "class.friend"]
mode = "run"
result = 42
*/
int r;
namespace N {
struct A {
  explicit operator int() const &;
};
} // namespace N
class B {
  friend N::A::operator int() const &;
  static constexpr int value = 42;
};
namespace N {
A::operator int() const & { return B::value; }
} // namespace N
using N::A;
int main() {
  A a;
  r = static_cast<int>(a);
  return r;
}
