/* cf-test
purpose = "Require an infallible scheduler for type erasure."
clauses = ["exec.task.scheduler"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <execution>
using namespace std::execution;
using std::this_thread::sync_wait;
struct S {
  using scheduler_concept = scheduler_tag;
  auto schedule() const { return just_error(42); }
  bool operator==(const S &) const { return true; }
  auto query(get_forward_progress_guarantee_t) const noexcept {
    return forward_progress_guarantee::parallel;
  }
};
int main() { task_scheduler s(S{}); } // cf-fail
