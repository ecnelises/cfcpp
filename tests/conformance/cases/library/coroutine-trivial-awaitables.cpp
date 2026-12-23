/* cf-test
purpose = "Check both trivial awaitables during constant evaluation."
clauses = ["coroutine.trivial.awaitables"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
constexpr bool check() {
  std::suspend_never n;
  std::suspend_always a;
  n.await_suspend({});
  a.await_suspend({});
  n.await_resume();
  a.await_resume();
  return n.await_ready() && !a.await_ready();
}
static_assert(check());
static_assert(noexcept(std::suspend_never{}.await_suspend({})));
int main() { return check() ? 42 : 1; }
