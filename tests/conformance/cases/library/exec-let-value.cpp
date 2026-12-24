/* cf-test
purpose = "Bind a value continuation in a closure"
clauses = ["exec.let", "exec.adapt.obj"]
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
  auto r = sync_wait(just(41) | let_value([](int &x) { return just(x + 1); }));
  return std::get<0>(*r);
}
