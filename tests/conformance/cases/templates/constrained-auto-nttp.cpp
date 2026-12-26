/* cf-test
purpose = "Enforce and subsume C++20 constrained placeholder auto NTTPs"
clauses = ["temp.param", "temp.constr.order", "over.match.best"]
mode = "run"
result = 0
years = [20, 23, 26]
*/
#include <type_traits>

template <class T>
concept Wide = sizeof(T) >= 4;

template <class T>
concept VeryWide = Wide<T> && sizeof(T) >= 8;

template <class T, class U>
concept SameAs = std::is_same_v<T, U>;

template <auto N> constexpr int pick() { return 1; }
template <Wide auto N> constexpr int pick() { return 2; }
template <VeryWide auto N> constexpr int pick() { return 3; }

template <class T, SameAs<T> auto N> constexpr T exact(T x) {
  return x + N;
}

template <Wide auto... Ns> constexpr long long sum_wide() {
  return (0LL + ... + Ns);
}

static_assert(pick<short(1)>() == 1);
static_assert(pick<42>() == 2);
static_assert(pick<42LL>() == 3);
static_assert(exact<int, 20>(22) == 42);
static_assert(sum_wide<10, 20L, 12LL>() == 42LL);

template <Wide auto N> constexpr auto only_wide() { return N; }
template <class T>
concept HasWide = requires { only_wide<T{1}>(); };
static_assert(HasWide<int>);
static_assert(!HasWide<short>);

int main() {
  return (pick<short(1)>() == 1 && pick<42>() == 2 && pick<42LL>() == 3 &&
          exact<int, 20>(22) == 42 && sum_wide<10, 20L, 12LL>() == 42LL)
             ? 0
             : 1;
}
