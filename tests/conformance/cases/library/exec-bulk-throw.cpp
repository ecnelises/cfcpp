/* cf-test
purpose = "Propagate an exception from an iteration through the error channel"
clauses = ["exec.bulk"]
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
    sync_wait(just() | bulk(seq, 50, [](int i) {
                if (i == 42)
                  throw i;
              }));
  } catch (int n) {
    return n;
  }
  return 0;
}
