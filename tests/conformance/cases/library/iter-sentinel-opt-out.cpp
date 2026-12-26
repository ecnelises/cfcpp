/* cf-test
purpose = "The disable_sized_sentinel_for customization makes distance traverse a non-common range even with both subtraction expressions."
clauses = ["iterator.concept.sizedsentinel", "range.iter.op.distance"]
mode = "run"
result = 42
*/
#include <cstddef>
#include <iterator>

int calls;
struct Stop {
  const int *p;
  friend bool operator==(int *i, Stop s) { return i == s.p; }
  friend std::ptrdiff_t operator-(int *i, Stop s) {
    ++calls;
    return i - s.p;
  }
  friend std::ptrdiff_t operator-(Stop s, int *i) {
    ++calls;
    return s.p - i;
  }
};
template<> inline constexpr bool std::disable_sized_sentinel_for<Stop, int *> = true;
static_assert(std::sentinel_for<Stop, int *>);
static_assert(!std::sized_sentinel_for<Stop, int *>);
int main() {
  int values[42]{};
  auto n = std::ranges::distance(values + 0, Stop{values + 42});
  return calls ? 1 : int(n);
}
