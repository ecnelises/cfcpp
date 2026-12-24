/* cf-test
purpose = "Apply composed closures to a value sender in order"
clauses = ["exec.then", "exec.adapt.obj"]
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
  auto c =
      then([](int n) { return n * 3; }) | then([](int n) { return n + 3; });
  auto r = sync_wait(just(13) | c);
  return std::get<0>(*r);
}
