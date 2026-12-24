/* cf-test
purpose = "Deliver a value on the starting scheduler"
clauses = ["exec.affine"]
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
  auto s = just(6) | then([](int x) { return x * 7; }) | affine;
  return std::get<0>(*sync_wait(s));
}
