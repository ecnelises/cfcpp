/* cf-test
purpose = "Pass a saved error by lvalue reference to its continuation"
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
  auto s = just_error(42) | let_error([](int &x) { return just(x); });
  return std::get<0>(*sync_wait(s));
}
