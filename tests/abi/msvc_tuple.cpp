#include <tuple>

static_assert(std::is_default_constructible_v<std::tuple<int>>);
static_assert(std::is_default_constructible_v<std::tuple<int, long>>);
static_assert(!std::is_default_constructible_v<std::tuple<int, int &>>);
static_assert(std::tuple_size_v<std::tuple<int, long>> == 2);
static_assert(std::get<1>(std::tuple<int, long>(20, 22)) == 22);

int main() {
  std::tuple<int, long> pair;
  if (std::get<int>(pair) != 0 || std::get<1>(pair) != 0)
    return 1;
  pair = std::make_tuple(20, 22L);
  auto joined = std::tuple_cat(std::tuple{20}, std::tuple{22L});
  if (pair != joined || !(pair < std::tuple{20, 23L}))
    return 2;
  auto [x, y] = joined;
  std::tie(x, y) = pair;
  std::tuple<int &, long> refs(x, y);
  ++std::get<0>(refs);
  if (x != 21 || (joined <=> pair) != 0)
    return 3;
  return std::apply([](int a, long b) { return int(a + b); }, pair);
}
