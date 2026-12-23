/* cf-test
purpose = "A barrier completion must be nothrow-invocable as an lvalue."
clauses = ["thread.barrier.class"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <barrier>
struct Task {
  void operator()() {}
};
std::barrier<Task> b(1, Task{}); // cf-fail
