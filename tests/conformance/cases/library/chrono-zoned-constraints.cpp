/* cf-test
purpose = "A handle without traits or local conversions enables only matching constructors."
clauses = ["time.zone.zonedtraits", "time.zone.zonedtime.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

struct Handle {};
using Z = zoned_time<seconds, Handle>;
static_assert(!std::is_default_constructible_v<Z>);
static_assert(!std::is_constructible_v<Z, std::string_view>);
static_assert(!std::is_constructible_v<Z, sys_seconds>);
static_assert(std::is_constructible_v<Z, Handle>);
static_assert(std::is_constructible_v<Z, Handle, sys_seconds>);
static_assert(!std::is_constructible_v<Z, Handle, local_seconds>);
static_assert(!std::is_constructible_v<Z, Handle, local_seconds, choose>);
int main() {
  Z z(Handle{}, sys_seconds{seconds(4)});
  return z.get_sys_time().time_since_epoch() == seconds(4) ? 42 : 1;
}
