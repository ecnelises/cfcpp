/* cf-test
purpose = "Decay a function and move a unique owner into its argument."
clauses = ["thread.thread.constr"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <thread>
#include <utility>
void run(std::unique_ptr<int> x, int *p) { *p = *x; }
int main() {
  int n = 0;
  std::thread t(run, std::make_unique<int>(42), &n);
  t.join();
  return n;
}
