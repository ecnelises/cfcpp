/* cf-test
purpose = "Recover a thrown exception from an earlier continuation"
clauses = ["exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include <exception>
#include <execution>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto r = sync_wait(just() | then([]() -> int { throw 41; }) |
                     upon_error([](std::exception_ptr p) {
                       try {
                         std::rethrow_exception(p);
                       } catch (int n) {
                         return n + 1;
                       }
                       return 0;
                     }));
  return std::get<0>(*r);
}
