/* cf-test
purpose = "Reject a promotion after a conversion function template and retain non-template members of class templates."
clauses = ["temp.deduct.conv", "over.ics.user", "over.match.conv"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Small {
  template<class T = short> operator T() const = delete;
};
struct Fixed {
  template<class = void> operator short() const { return 12; }
};
template<class T> struct Ordinary {
  operator T() const { return 30; }
};
struct Choice {
  template<class T = void> operator short() { return 1; }
  operator int() const { return 42; }
};
static_assert(std::is_convertible_v<Fixed, short>);
static_assert(!std::is_convertible_v<Fixed, int>);
static_assert(!std::is_constructible_v<long, Fixed>);
static_assert(!std::is_convertible_v<Fixed, double>);
static_assert(!std::is_convertible_v<Small, short>);
static_assert(std::is_convertible_v<Ordinary<short>, int>);

int main() {
  Choice value;
  int n = value;
  if (n != 42)
    return 1;
  short small = Fixed{};
  int other = Ordinary<short>{};
  return small + other;
}
