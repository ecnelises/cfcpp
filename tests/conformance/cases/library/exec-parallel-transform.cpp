/* cf-test
purpose = "Preserve scheduler identity across bulk transformation"
clauses = ["exec.par.scheduler", "exec.snd.transform"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include "parallel_backend.hpp"
#include <execution>

namespace ex = std::execution;
using namespace ex;
int main() {
  auto s = schedule(get_parallel_scheduler()) | bulk(par, 8, [](int i) {});
  auto a = get_completion_scheduler<set_value_t>(get_env(s));
  auto b = get_completion_scheduler<set_value_t>(
      get_env(transform_sender(s, env<>{})));
  return a == b ? 42 : 1;
}
