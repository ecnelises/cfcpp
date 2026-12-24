/* cf-test
purpose = "Acquire nested associations and reject acquisition after join"
clauses = ["exec.simple.counting.token", "exec.simple.counting.mem"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  simple_counting_scope s;
  auto t = s.get_token();
  int n = 0;
  {
    auto a = t.try_associate();
    auto b = a.try_associate();
    if (a && b)
      n = 42;
  }
  auto r = sync_wait(s.join());
  return r && !t.try_associate() ? n : 0;
}
