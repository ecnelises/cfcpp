/* cf-test
purpose = "Keep saved values alive while the next sender uses them by reference"
clauses = ["exec.let"]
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
  int seen = 0;
  auto s = just(41) | let_value([&](int &a) {
             seen = a;
             return just() | then([&a]() { return a + 1; });
           });
  if (seen != 0)
    return 0;
  auto r = sync_wait(s);
  return seen == 41 ? std::get<0>(*r) : 0;
}
