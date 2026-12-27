/* cf-test
purpose = "Use the better constructor when forming a class temporary for a reference."
clauses = ["dcl.init.ref", "over.match.copy", "over.match.ref", "meta.rel"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Source;
struct Target {
  int n;
  Target(Source &, int value = 14) noexcept : n(value) {}
  Target(int value) : n(value) {}
};
struct Source {
  operator Target() const { return 1; }
};
static_assert(std::is_nothrow_convertible_v<Source &, const Target &>);
static_assert(std::is_nothrow_constructible_v<const Target &, Source &>);
static_assert(!std::is_nothrow_convertible_v<const Source &, const Target &>);
int take(Target &&value) { return value.n; }
int main() {
  Source source;
  const Target &copy = source;
  const Target &direct(source);
  return copy.n + direct.n + take(source);
}
