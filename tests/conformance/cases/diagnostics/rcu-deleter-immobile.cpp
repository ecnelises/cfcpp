/* cf-test
purpose = "Require the free retirement deleter to be move constructible."
clauses = ["saferecl.rcu.domain.func"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <rcu>
struct Immobile {
  Immobile() = default;
  Immobile(const Immobile &) = delete;
  Immobile(Immobile &&) = delete;
  void operator()(int *) {}
};
int main() {
  int i = 0;
  std::rcu_retire(&i, Immobile{}); // cf-fail
}
