/* cf-test
purpose = "Return a zero-length pointer array from an empty tuple through apply."
clauses = ["array.overview", "tuple.apply"]
mode = "run"
result = 42
*/
#include <array>
#include <tuple>
struct Entry {
  template<class... T> auto operator()(T &...x) {
    return std::array<int *, sizeof...(T)>{{&x...}};
  }
};
int main() {
  std::tuple<> t;
  auto p = std::apply(Entry{}, t);
  return p.empty() ? 42 : 1;
}
