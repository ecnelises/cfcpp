/* cf-test
purpose = "Assign a derived source to engaged and disengaged optional base objects with a nontrivial member at a nonzero offset."
clauses = ["optional.assign", "meta.unary.prop", "meta.rel", "class.copy.ctor"]
mode = "run"
result = 42
*/
#include <optional>
#include <string>
#include <type_traits>
#include <utility>

struct Prefix { int number; };
struct Base { std::string text; };
struct Derived : Prefix, Base {};
struct Hidden : private Base {};
struct Left : Base {};
struct Right : Base {};
struct Diamond : Left, Right {};
struct Deleted { Deleted(const Deleted &) = delete; };
struct Child : Deleted {};
struct Throw { Throw(const Throw &) noexcept(false); };
struct Input : Throw {};

static_assert(std::is_constructible_v<Base, Derived>);
static_assert(std::is_nothrow_constructible_v<Base, Derived &&>);
static_assert(!std::is_trivially_constructible_v<Base, Derived>);
static_assert(!std::is_constructible_v<Base, volatile Derived &>);
static_assert(!std::is_constructible_v<Base, Hidden>);
static_assert(!std::is_constructible_v<Base, Diamond>);
static_assert(!std::is_convertible_v<Child &, Deleted>);
static_assert(std::is_convertible_v<Input &, Throw>);
static_assert(!std::is_nothrow_convertible_v<Input &, Throw>);
static_assert(std::is_assignable_v<std::optional<Base> &, Derived>);

int main() {
  std::optional<Base> result;
  Derived d{{9}, {"first"}};
  result = d;
  if (!result || result->text != "first" || d.text != "first")
    return 1;
  d.text = "second";
  result = std::move(d);
  return result->text == "second" ? 42 : 2;
}
