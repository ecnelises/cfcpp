/* cf-test
purpose = "Throw for a zone identifier with a valid prefix and trailing bytes."
clauses = ["time.zone.db.tzdb", "time.zone.db.access"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

int main() {
  try {
    locate_zone(std::string_view("UTC\0x", 5));
  } catch (const std::runtime_error &e) {
    return e.what()[0] ? 42 : 1;
  }
  return 2;
}
