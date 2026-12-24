/* cf-test
purpose = "Rethrow an error from a query on the waiting thread"
clauses = ["exec.sync.wait", "exec.read.env"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct Q {
  int operator()(const auto &) const { throw 42; }
};
int main() {
  try {
    sync_wait(read_env(Q{}));
  } catch (int x) {
    return x;
  }
  return 0;
}
