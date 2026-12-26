/* cf-test
purpose = "Support C++20 conditional explicit(expr) and noexcept(expr) in semantic templates"
clauses = ["module.interface", "dcl.fct.spec", "except.spec"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_conditional_specs.cppm"]
*/
#include <type_traits>
import semantic_conditional_specs;

static_assert(std::is_convertible_v<int, Guard<int>>);
static_assert(!std::is_convertible_v<double, Guard<double>>);
static_assert(std::is_constructible_v<Guard<double>, double>);
static_assert(std::is_convertible_v<Guard<int>, int>);
static_assert(!std::is_convertible_v<Guard<double>, double>);

constexpr Guard<int> g_int = 7;
constexpr Guard<double> g_dbl(3.0);

static_assert(noexcept(Guard<int>(1)));
static_assert(!noexcept(Guard<double>(1.0)));
static_assert(noexcept(g_int.get()));
static_assert(!noexcept(g_dbl.get()));
static_assert(noexcept(int(g_int)));
static_assert(!noexcept(double(g_dbl)));
static_assert(noexcept(pass(1)));
static_assert(!noexcept(pass(1.0)));

int main() {
  Guard<int> gi = 21;
  Guard<double> gd(2.0);
  int a = gi;
  int b = int(double(gd));
  int c = gi.get() + int(gd.get()) + pass(19);
  return (a == 21 && b == 2 && c == 42) ? 0 : 1;
}
