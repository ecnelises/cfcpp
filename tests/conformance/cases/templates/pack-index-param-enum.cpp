/* cf-test
purpose = "Pack indexing accepts unscoped enumerators and treats pack-index-specifiers as non-deduced contexts in function template parameter lists."
clauses = ["expr.prim.pack.index", "temp.deduct.type"]
mode = "run"
result = 42
years = [26]
*/
#include <type_traits>

enum Idx { Zero = 0, One = 1 };

template <class... Ts>
constexpr auto pick(Ts... args) {
  return args...[One];
}

template <class... Ts>
using SecondType = Ts...[One];

template <class... Ts>
constexpr int read_first(const Ts...[Zero]& x, Ts...[One] y) {
  return x + static_cast<int>(y);
}

static_assert(pick(10, 42, 30) == 42);
static_assert(std::is_same_v<SecondType<int, double>, double>);
static_assert(read_first<int, double>(40, 2.0) == 42);

int main() {
  return read_first<int, double>(pick(1, 20), 22.0);
}
