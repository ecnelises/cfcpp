/* cf-test
purpose = "Deliver the result of an eagerly started sender"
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
  auto f = spawn_future(just(42), s.get_token());
  auto r = sync_wait(std::move(f));
  auto j = sync_wait(s.join());
  return r && j ? std::get<0>(*r) : 0;
}
