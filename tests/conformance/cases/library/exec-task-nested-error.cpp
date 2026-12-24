/* cf-test
purpose = "Catch a nested task error in the outer task"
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
task<int> g() {
  throw 42;
  co_return 0;
}
task<int> f() {
  try {
    co_return co_await g();
  } catch (int n) {
    co_return n;
  }
}
int main() {
  auto r = sync_wait(f());
  return r ? std::get<0>(*r) : 1;
}
