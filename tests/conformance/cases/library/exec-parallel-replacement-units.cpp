/* cf-test
purpose = "Replace the parallel backend from another translation unit"
clauses = ["exec.parschedrepl.query", "exec.par.scheduler"]
mode = "run"
result = 42
years = [26]
hosted = true
units = ["units/parallel-backend.cc"]
*/
#include <execution>
int main() {
  auto r = std::this_thread::sync_wait(
      std::execution::schedule(std::execution::get_parallel_scheduler()));
  return r ? 1 : 42;
}
