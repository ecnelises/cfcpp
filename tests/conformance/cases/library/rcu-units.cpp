/* cf-test
purpose = "Share the default domain and the current thread protection depth across translation units."
clauses = ["saferecl.rcu.domain.func", "saferecl.rcu.domain.members", "dcl.inline"]
mode = "run"
result = 42
years = [26]
hosted = true
units = ["units/rcu-domain.cc"]
*/
#include <rcu>
std::rcu_domain *domain();
void defer(int *);
void leave();
int main() {
  int n = 0;
  auto &d = std::rcu_default_domain();
  if (domain() != &d)
    return 1;
  d.lock();
  defer(&n);
  if (n)
    return 2;
  leave();
  std::rcu_barrier();
  return n;
}
