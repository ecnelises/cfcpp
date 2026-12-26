/* cf-test
purpose = "Out-of-bounds and negative C++26 pack indexing errors in immediate contexts act as substitution failures in overloads, requires-expressions, and std::meta::can_substitute."
clauses = ["temp.deduct", "expr.prim.pack.index"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>

template <class... Ts> constexpr int pick(Ts...[5]) { return 1; }
template <class... Ts> constexpr int pick(...) { return 42; }
static_assert(pick<int, double>(0) == 42);

template <class... Ts>
concept HasThird = requires { typename Ts...[2]; };
static_assert(!HasThird<int, double>);
static_assert(HasThird<int, double, char>);

template <class... Ts>
concept ValidNeg = requires { typename Ts...[-1]; };
static_assert(!ValidNeg<int, double>);

template <class... Ts>
concept HasThirdExpr = requires(Ts... xs) { xs...[2]; };
static_assert(!HasThirdExpr<int, double>);
static_assert(HasThirdExpr<int, double, char>);

template <class... Ts> using Third = Ts...[2];
static_assert(!std::meta::can_substitute(^^Third, {^^int, ^^double}));
static_assert(std::meta::can_substitute(^^Third, {^^int, ^^double, ^^char}));

int main() { return pick<int, double>(0); }
