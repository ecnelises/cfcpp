/* cf-test
purpose = "Round-trip subsecond fields through the component precision."
clauses = ["time.hms.members", "time.hms.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

using D = duration<long long, std::ratio<7, 8>>;
static_assert(std::is_same_v<hh_mm_ss<D>::precision, milliseconds>);
static_assert(noexcept(hh_mm_ss<D>()));
constexpr hh_mm_ss<D> a(D(-9));
static_assert(static_cast<milliseconds>(a) == -7875ms);
constexpr hh_mm_ss<minutes> b;
static_assert(b.to_duration() == 0s && !b.is_negative());
int main() { return hh_mm_ss<D>(D(48)).seconds().count(); }
