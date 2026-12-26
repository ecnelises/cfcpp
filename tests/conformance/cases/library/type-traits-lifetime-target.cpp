/* cf-test
purpose = "Test the target type in a C++26 lifetime query without evaluating an invalid constant conversion."
clauses = ["meta.const.eval", "expr.const.core"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_is_within_lifetime = 202603}
*/
#include <type_traits>
static_assert(__cpp_lib_is_within_lifetime >= 202603L);
struct Left {
  int padding;
};
struct Base {
  int x;
};
struct Derived : Left, Base {};
constexpr int value = 42;
constexpr const void *erased = &value;
static_assert(noexcept(std::is_within_lifetime<int>(erased)));
static_assert(std::is_within_lifetime(erased));
static_assert(std::is_within_lifetime<int>(erased));
static_assert(!std::is_within_lifetime<unsigned>(erased));

consteval bool check() {
  Derived d{};
  Base plain{};
  Base *subobject = &d;
  union U {
    int i;
    float f;
  };
  U u{42};
  const void *active = &u.i;
  const void *inactive = &u.f;
  const void *end = &u.i + 1;
  const void *null = nullptr;
  return std::is_within_lifetime<int>(active) &&
         !std::is_within_lifetime<float>(active) &&
         !std::is_within_lifetime<float>(inactive) &&
         !std::is_within_lifetime<int>(end) &&
         !std::is_within_lifetime<int>(null) &&
         std::is_within_lifetime<Base>(&d) &&
         std::is_within_lifetime<Derived>(subobject) &&
         !std::is_within_lifetime<Derived>(&plain);
}
static_assert(check());
int main() { return check() ? 42 : 1; }
