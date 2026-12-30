/* cf-test
purpose = "Initialize zero and one element through the outer list."
clauses = ["array.overview", "temp.variadic"]
mode = "run"
result = 42
*/
#include <array>
template<class... T> constexpr auto make(T... t) {
  return std::array<int, sizeof...(T)>{t...};
}
int main() {
  constexpr auto a = make();
  constexpr auto b = make(42);
  return a.empty() ? b[0] : 0;
}
