/* cf-test
purpose = "Rethrow the exception raised by a continuation"
clauses = ["exec.then", "exec.sync.wait"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  try {
    sync_wait(just() | then([]() -> int { throw 42; }));
  } catch (int e) {
    return e;
  }
  return 0;
}
