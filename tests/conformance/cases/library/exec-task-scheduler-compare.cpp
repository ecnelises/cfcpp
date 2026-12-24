/* cf-test
purpose = "Compare wrapped schedulers by concrete type and value"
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
  run_loop l;
  auto sch = l.get_scheduler();
  task_scheduler s(sch);
  return s == sch && sch == s && task_scheduler(sch) == s &&
                 s != inline_scheduler{}
             ? 42
             : 0;
}
