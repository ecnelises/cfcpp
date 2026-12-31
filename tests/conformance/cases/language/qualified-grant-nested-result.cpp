/* cf-test
purpose = "Resolve a conversion type alias declared by the nominated class."
clauses = ["class.conv.fct", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
int r;
namespace N {
struct A {
  using I = int;
  operator I() const;
};
} // namespace N
class B {
  friend N::A::operator I() const;
  static constexpr int value = 42;
};
namespace N {
A::operator I() const { return B::value; }
} // namespace N
using N::A;
int main() {
  r = A{};
  return r;
}
