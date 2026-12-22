/* cf-test
purpose = "The deleted fallback blocks an unconstrained swap template during argument-dependent lookup"
clauses = ["concept.swappable","temp.func.order"]
mode = "run"
result = 42
hosted = true
*/
#include <concepts>
namespace n {
struct X {
  int n;
};
template <class T> void swap(T &, T &) { static_assert(sizeof(T) == 0); }
} // namespace n
int main() {
  n::X a{1}, b{42};
  std::ranges::swap(a, b);
  return a.n;
}
