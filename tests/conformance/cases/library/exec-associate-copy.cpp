/* cf-test
purpose = "Try a new association when copying an associated sender"
clauses = ["exec.associate"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  simple_counting_scope s;
  auto src = just(42) | associate(s.get_token());
  auto copy = src;
  s.close();
  auto a = sync_wait(src);
  auto b = sync_wait(std::move(src));
  auto c = sync_wait(std::move(copy));
  auto j = sync_wait(s.join());
  return !a && b && c && j ? 42 : 0;
}
