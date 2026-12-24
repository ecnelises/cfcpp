/* cf-test
purpose = "Forward a value through the scheduling customization point"
clauses = ["exec.schedule.from"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto s = schedule_from(just(42));
  return std::get<0>(*sync_wait(s));
}
