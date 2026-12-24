/* cf-test
purpose = "Cover the index range exactly once using chunk bounds"
clauses = ["exec.bulk"]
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
  auto s = just(21) | bulk_chunked(par, 7, [](int a, int b, int &n) {
             for (int i = a; i < b; ++i)
               n += i;
           });
  return std::get<0>(*sync_wait(s));
}
