/* cf-test
purpose = "Aggregate deduction binds array members by reference to const array without decaying."
clauses = ["over.match.class.deduct", "dcl.type.class.deduct"]
mode = "run"
result = 42
*/
#include <type_traits>
template <class T, int N> struct Arr {
  T data[N];
};
template <class T, class U> struct Wrap {
  T values[2];
  U extra;
};
constexpr Arr a{{10, 20, 12}};
static_assert(std::is_same_v<decltype(a), const Arr<int, 3>>);
constexpr Arr s{"hi"};
static_assert(std::is_same_v<decltype(s), const Arr<char, 3>>);
constexpr Wrap w{{10, 32}, 0L};
static_assert(std::is_same_v<decltype(w), const Wrap<int, long>>);
int main() {
  int from_arr = a.data[0] + a.data[1] + a.data[2];
  int from_wrap = w.values[0] + w.values[1] + static_cast<int>(w.extra);
  return (from_arr == 42 && from_wrap == 42 && s.data[0] == 'h') ? 42 : 1;
}
