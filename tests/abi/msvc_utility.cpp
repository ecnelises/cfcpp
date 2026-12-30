// Compile directly against the installed Microsoft <utility>. Keep the
// macro form active to exercise parenthesized min and max declarations.
#define min(a, b) unexpected_macro_use
#define max(a, b) unexpected_macro_use
#include <utility>

struct Less {
  constexpr bool operator()(int a, int b) const noexcept { return a < b; }
};

template<class T> constexpr auto split(T &&value) {
  return std::make_pair(std::forward<T>(value), 22);
}

static_assert((std::max)(1, 2, Less{}) == 2);
static_assert((std::min)(40, 42) == 40);
static_assert(std::cmp_less(-1, 42u) && !std::in_range<unsigned>(-1));
static_assert(std::get<1>(split(20)) == 22);
template <size_t... I> constexpr size_t sum(std::index_sequence<I...>) {
  return (0 + ... + I);
}
static_assert(sum(std::make_index_sequence<8>{}) == 28);
static_assert(std::is_same_v<std::make_integer_sequence<short, 3>,
                             std::integer_sequence<short, 0, 1, 2>>);

int main() {
  int n = 20;
  auto [a, b] = split(n);
  int saved = std::exchange(n, b);
  std::pair p{n, saved};
  std::swap(p.first, p.second);
  if (p.first != a || p.second != b)
    return 1;
  return std::as_const(p).first + p.second;
}
