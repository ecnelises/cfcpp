/* cf-test
purpose = "Report an exception from the continuation to the waiting receiver"
clauses = ["exec.let"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto s =
      just(41) | let_value([](int &n) -> decltype(just(0)) { throw n + 1; });
  try {
    sync_wait(s);
  } catch (int value) {
    return value;
  }
  return 0;
}
