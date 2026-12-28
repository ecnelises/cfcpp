/* cf-test
purpose = "Recognize an empty shared subobject in a lifetime query, including a non-virtual downcast within it."
clauses = ["meta.const.eval", "expr.const", "class.mi", "basic.life", "expr.static.cast"]
years = [26]
reference_requires = {__cpp_lib_is_within_lifetime = 202603}
mode = "run"
result = 42
*/
#include <type_traits>
struct Empty {};
struct Tag : Empty {};
struct Other : Empty {};
struct Object : virtual Tag {
  int value = 0;
};

constexpr Object source[2]{};
constexpr const Empty *base = &source[1];
static_assert(std::is_within_lifetime(base));
static_assert(std::is_within_lifetime<Tag>(base));
static_assert(!std::is_within_lifetime<Other>(base));

consteval int check() {
  Object values[2]{};
  for (int i = 0; i != 2; ++i) {
    Tag *t = &values[i];
    Empty *e = t;
    if (!std::is_within_lifetime(t) || !std::is_within_lifetime(e))
      return 1;
    if (!std::is_within_lifetime<Tag>(e) || std::is_within_lifetime<Other>(e))
      return 2;
  }
  return 42;
}
static_assert(check() == 42);
int main() { return check(); }
