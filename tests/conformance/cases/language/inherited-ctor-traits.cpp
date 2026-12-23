/* cf-test
purpose = "Account for default member initialization in exception and construction traits."
clauses = ["class.inhctor.init", "meta.unary.prop", "except.spec"]
mode = "run"
result = 42
hosted = true
*/
#include <type_traits>
struct Base {
  Base(int) noexcept {}
};
struct Member {
  Member() noexcept(false) {}
};
struct Derived : Base {
  using Base::Base;
  Member m;
};
struct Ref : Base {
  using Base::Base;
  int &r;
};
struct NoDefault {
  NoDefault() = delete;
};
struct Failed : Base {
  using Base::Base;
  NoDefault m;
};
static_assert(!std::is_default_constructible_v<Derived>);
static_assert(std::is_constructible_v<Derived, int>);
static_assert(!std::is_nothrow_constructible_v<Derived, int>);
static_assert(!noexcept(Derived(0)));
static_assert(!std::is_constructible_v<Ref, int>);
static_assert(!std::is_constructible_v<Failed, int>);
int main() {
  Derived d(5);
  return 42;
}
