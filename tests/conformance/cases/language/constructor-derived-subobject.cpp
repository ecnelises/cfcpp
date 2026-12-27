/* cf-test
purpose = "Move from a secondary base subobject and propagate the selected member's exception specification."
clauses = ["over.match.ctor", "class.copy.ctor", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Member {
  int n = 0;
  Member() = default;
  Member(const Member &) : n(1) {}
  Member(Member &&source) noexcept : n(source.n) { source.n = 0; }
};
struct Prefix { int extra; };
struct Base { Member member; };
struct Derived : Prefix, Base {};
static_assert(std::is_nothrow_constructible_v<Base, Derived>);
static_assert(!std::is_nothrow_constructible_v<Base, const Derived &>);
int main() {
  Derived d;
  d.member.n = 42;
  Base result(static_cast<Derived &&>(d));
  return d.member.n == 0 ? result.member.n : 0;
}
