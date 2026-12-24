/* cf-test
purpose = "Move-assign an intrusive deleter and invoke it after the matching unlock."
clauses = ["saferecl.rcu.base", "saferecl.rcu.domain.members"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <rcu>
struct D {
  int *result;
  D() = default;
  explicit D(int *p) : result(p) {}
  D(const D &) = delete;
  D(D &&) = default;
  D &operator=(D &&) = default;
  template <class T> void operator()(T *x) {
    *result = x->n;
    delete x;
  }
};
struct Obj : std::rcu_obj_base<Obj, D> {
  int n = 42;
};
int main() {
  int n = 0;
  auto &d = std::rcu_default_domain();
  auto p = new Obj;
  d.lock();
  p->retire(D(&n), d);
  if (n)
    return 1;
  d.unlock();
  std::rcu_barrier(d);
  return n;
}
