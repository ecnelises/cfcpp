#include <rcu>
std::rcu_domain *domain() { return &std::rcu_default_domain(); }
void defer(int *n) {
  std::rcu_retire(n, [](int *p) { *p = 42; });
}
void leave() { std::rcu_default_domain().unlock(); }
