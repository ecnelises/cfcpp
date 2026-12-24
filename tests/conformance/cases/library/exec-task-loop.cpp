/* cf-test
purpose = "Repeatedly await a sender at the same suspension point"
clauses = ["task.promise"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
task<int> f() {
  int n = 0;
  for (int i = 0; i < 7; ++i)
    n += co_await just(6);
  co_return n;
}
int main() {
  auto r = sync_wait(f());
  return r ? std::get<0>(*r) : 1;
}
