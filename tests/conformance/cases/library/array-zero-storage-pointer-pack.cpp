/* cf-test
purpose = "Convert an expanded pack of addresses to base pointers even when the pack is empty."
clauses = ["array.overview", "temp.variadic"]
mode = "run"
result = 42
*/
#include <array>
struct U {};
struct D : U {};
template<class... T> std::array<U *, sizeof...(T)> mk(T &...x) {
  return {{&x...}};
}
int main() {
  D d;
  U u;
  auto a = mk();
  auto b = mk(d, u);
  return a.empty() && b[0] == &d && b[1] == &u ? 42 : 1;
}
