/* cf-test
purpose = "Unformatted extraction preserves the stream width and honors failbit exceptions."
clauses = ["time.parse"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

int main() {
  std::istringstream in(" 2000");
  year y(1984);
  in.width(1);
  in.exceptions(std::ios_base::failbit);
  try {
    in >> parse("%Y", y);
    return 1;
  } catch (const std::ios_base::failure &) {
  }
  if (!in.fail() || y != year(1984))
    return 2;
  in.clear();
  in >> parse(" %Y", y);
  return in && y == year(2000) && in.width() == 1 ? 42 : 3;
}
