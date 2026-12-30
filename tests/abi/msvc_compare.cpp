#include <bit>
#include <compare>

struct Measurement {
  int id;
  double value;
  auto operator<=>(const Measurement &) const = default;
};

constexpr int positions[2]{};
static_assert((positions <=> positions + 1) == std::strong_ordering::less);
static_assert((3 <=> 3) == std::strong_ordering::equal);
static_assert(Measurement{1, 2.0} < Measurement{1, 3.0});
static_assert(std::three_way_comparable<int>);
static_assert(std::three_way_comparable<double>);

std::partial_ordering compare(double a, double b) { return a <=> b; }

int main() {
  double nan = std::bit_cast<double>(0x7ff8000000000000ULL);
  if (compare(nan, 1.0) != std::partial_ordering::unordered ||
      compare(0.0, -0.0) != std::partial_ordering::equivalent)
    return 1;
  int x = 19, y = 21;
  auto order = x++ <=> y++;
  if (order >= 0 || !(Measurement{y, 1.0} > Measurement{x, 3.0}))
    return 2;
  return x + y;
}
