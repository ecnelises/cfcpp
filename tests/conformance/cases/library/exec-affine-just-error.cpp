/* cf-test
purpose = "Deliver a synchronous error"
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
  auto s = affine(just_error(42)) | upon_error([](int n) { return n; });
  return std::get<0>(*sync_wait(s));
}
