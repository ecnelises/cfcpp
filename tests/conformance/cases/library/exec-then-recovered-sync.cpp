/* cf-test
purpose = "Complete a chain through all three completion handlers."
clauses = ["exec.snd.general", "exec.get.compl.sched", "exec.get.compl.domain", "exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include <exception>
#include <execution>
#include <tuple>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto s = just_stopped() | upon_stopped([]() noexcept { return 6; }) |
           then([](int n) { return n * 7; }) |
           upon_error([](std::exception_ptr) { return 0; });
  auto r = sync_wait(std::move(s));
  return r ? std::get<0>(*r) : 1;
}
