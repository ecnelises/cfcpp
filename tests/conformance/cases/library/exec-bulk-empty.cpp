/* cf-test
purpose = "Skip calls for an empty chunked index space"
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
  int n = 0;
  auto r = sync_wait(just() | bulk_chunked(seq, 0, [&](int, int) { ++n; }));
  return r && n == 0 ? 42 : 0;
}
