/* cf-test
purpose = "Deliver an rvalue reference result"
clauses = ["task.promise"]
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
int x = 42;
task<int &&> f() { co_return std::move(x); }
int main() {
  auto r = sync_wait(f());
  return r ? std::get<0>(*r) : 1;
}
