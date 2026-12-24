/* cf-test
purpose = "Pass joined results to one continuation"
clauses = ["exec.when.all", "exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
int main() {
  auto s =
      when_all(just(40), just(2)) | then([](int a, int b) { return a + b; });
  return std::get<0>(*std::this_thread::sync_wait(s));
}
