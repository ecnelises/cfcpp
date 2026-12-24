/* cf-test
purpose = "Transfer a thrown exception"
clauses = ["exec.affine"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto s = just(42) | then([](int n) -> int { throw n; }) | affine;
  try {
    sync_wait(s);
  } catch (int n) {
    return n;
  }
  return 1;
}
