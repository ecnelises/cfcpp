/* cf-test
purpose = "Retain forward progress through erasure and copying"
clauses = ["exec.task.scheduler"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
int main() {
  task_scheduler s(inline_scheduler{});
  task_scheduler z(s);
  return z == s && get_forward_progress_guarantee(z) ==
                       forward_progress_guarantee::weakly_parallel
             ? 42
             : 0;
}
