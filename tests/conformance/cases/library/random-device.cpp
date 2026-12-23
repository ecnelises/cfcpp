/* cf-test
purpose = "Obtain random words and check the range without assuming distinct samples."
clauses = ["rand.device", "rand.req.urng"]
mode = "run"
result = 42
hosted = true
*/
#include <limits>
#include <random>
#include <type_traits>
using Device = std::random_device;
static_assert(std::is_same_v<Device::result_type, unsigned>);
static_assert(!std::is_copy_constructible_v<Device>);
static_assert(!std::is_copy_assignable_v<Device>);
static_assert(std::uniform_random_bit_generator<Device>);
static_assert(Device::min() == 0);
static_assert(Device::max() == std::numeric_limits<unsigned>::max());
static_assert(noexcept(std::declval<const Device &>().entropy()));
int main() {
  Device source;
  double entropy = source.entropy();
  if (!(entropy >= 0 && entropy <= std::numeric_limits<unsigned>::digits))
    return 1;
  std::minstd_rand engine(source());
  auto x = engine();
  return engine.min() <= x && x <= engine.max() ? 42 : 2;
}
