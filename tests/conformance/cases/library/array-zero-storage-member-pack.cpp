/* cf-test
purpose = "Expand dependent initializer lists for zero and one element in a constructor."
clauses = ["array.overview", "class.base.init"]
mode = "run"
result = 42
*/
#include <array>
template<class... T> struct Holder {
  std::array<int, sizeof...(T)> x;
  constexpr Holder(T... t) : x{{int(t)...}} {}
};
int main() {
  constexpr Holder<> a;
  constexpr Holder<int> b(42);
  return a.x.empty() ? b.x[0] : 1;
}
