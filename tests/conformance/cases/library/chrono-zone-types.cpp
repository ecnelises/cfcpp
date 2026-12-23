/* cf-test
purpose = "Expose movable zone and link objects with immutable names."
clauses = ["time.zone.overview", "time.zone.link.overview", "time.zone.link.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

static_assert(std::is_move_constructible_v<time_zone> &&
              std::is_move_assignable_v<time_zone>);
static_assert(std::is_move_constructible_v<time_zone_link> &&
              std::is_move_assignable_v<time_zone_link>);
static_assert(!std::is_copy_constructible_v<time_zone> &&
              !std::is_copy_assignable_v<time_zone_link>);
static_assert(noexcept(std::declval<const time_zone &>().name()));
static_assert(noexcept(std::declval<const time_zone_link &>().target()));
static_assert(std::is_same_v<decltype(std::declval<time_zone>().name()),
                             std::string_view>);
int main() { return 42; }
