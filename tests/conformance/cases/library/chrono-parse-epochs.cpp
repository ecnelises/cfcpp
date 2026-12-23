/* cf-test
purpose = "TAI, GPS and file clock input use their own epochs and honor the supplied offsets."
clauses = ["time.parse", "time.clock.tai.nonmembers", "time.clock.gps.nonmembers", "time.clock.file.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

int main() {
  std::istringstream in(
      "1958-01-01 03:00 +0300 1980-01-06 05:30 +0530 1969-12-31 23:55 -0005");
  tai_seconds a;
  gps_seconds b;
  file_time<seconds> c;
  in >> parse("%F %R %z ", a) >> parse("%F %R %z ", b) >> parse("%F %R %z", c);
  return in && a == tai_seconds{} && b == gps_seconds{} &&
                 c == file_time<seconds>{}
             ? 42
             : 1;
}
