/* cf-test
purpose = "Compare the conversion object's cv-qualification with a converting constructor's first parameter, including default arguments."
clauses = ["over.match.copy", "over.match.best", "over.ics.rank", "meta.rel"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Source;
struct ByConstructor {
  int value;
  constexpr ByConstructor(Source &, int n = 20) noexcept : value(n) {}
  constexpr ByConstructor(int n) : value(n) {}
};
struct ByMethod {
  int value;
  constexpr ByMethod(const Source &) : value(2) {}
  constexpr ByMethod(int n) : value(n) {}
};
struct Source {
  constexpr operator ByConstructor() const { return 1; }
  constexpr operator ByMethod() noexcept { return 22; }
};
static_assert(std::is_nothrow_convertible_v<Source &, ByConstructor>);
static_assert(!std::is_nothrow_convertible_v<const Source &, ByConstructor>);
static_assert(std::is_nothrow_convertible_v<Source &, ByMethod>);
constexpr int take(ByMethod d) { return d.value; }
constexpr ByConstructor make(Source &s) { return s; }
constexpr int test() {
  Source source;
  ByConstructor a = source;
  ByMethod b = source;
  if (a.value != 20 || b.value != 22 || ByMethod(source).value != 2)
    return 1;
  return make(source).value + take(source);
}
static_assert(test() == 42);
int main() { return test(); }
