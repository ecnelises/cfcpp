/* cf-test
purpose = "A jump cannot resume the saved execution state of another thread."
clauses = ["csetjmp.syn"]
mode = "vm-ub"
code = "E.vm.ub.longjmp"
*/
#include <csetjmp>
#include <thread>
std::jmp_buf env;
void work() {
  std::longjmp(env, 1); // cf-fail
}
int main() {
  if (!setjmp(env)) {
    std::thread worker(work);
    worker.join();
  }
  return 0;
}
