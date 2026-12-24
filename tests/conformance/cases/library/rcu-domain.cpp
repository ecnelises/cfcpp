/* cf-test
purpose = "Use the same non-copyable static domain for all default operations."
clauses = ["saferecl.rcu.domain.general", "saferecl.rcu.domain.func"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <rcu>
#include <type_traits>
using R = std::rcu_domain;
static_assert(!std::is_default_constructible_v<R>);
static_assert(!std::is_copy_constructible_v<R>);
static_assert(!std::is_move_constructible_v<R>);
static_assert(!std::is_copy_assignable_v<R>);
static_assert(noexcept(std::rcu_synchronize()) && noexcept(std::rcu_barrier()));
int main() {
  auto &d = std::rcu_default_domain();
  if (&d != &std::rcu_default_domain())
    return 1;
  d.lock();
  if (!d.try_lock())
    return 2;
  d.unlock();
  d.unlock();
  std::rcu_synchronize();
  return 42;
}
