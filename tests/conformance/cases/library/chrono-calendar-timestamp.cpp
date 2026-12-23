/* cf-test
purpose = "Write time points on either side of the epoch including the first nanosecond."
clauses = ["time.hms.nonmembers", "time.clock.system.nonmembers", "time.clock.file.nonmembers", "time.clock.local"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

int main() {
  std::ostringstream o;
  o << sys_days{} << " " << sys_seconds{-1s} << " "
    << file_time<milliseconds>{7ms} << " " << local_days{days(-1)} << " "
    << hh_mm_ss{-4083007ms} << " " << sys_time<nanoseconds>{nanoseconds::min()};
  return o.str() == "1970-01-01 1969-12-31 23:59:59 1970-01-01 00:00:00.007 "
                    "1969-12-31 -01:08:03.007 1677-09-21 00:12:43.145224192"
             ? 42
             : 1;
}
