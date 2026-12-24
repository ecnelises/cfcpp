/* cf-test
purpose = "Run a synchronous continuation before connecting the future"
clauses = ["exec.spawn.future"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <tuple>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  simple_counting_scope s;
  int n = 0;
  auto f = spawn_future(just(40) | then([&](int v) {
                          n = v;
                          return v + 2;
                        }),
                        s.get_token());
  if (n != 40)
    return 1;
  auto r = sync_wait(std::move(f));
  auto j = sync_wait(s.join());
  return r && j ? std::get<0>(*r) : 0;
}
