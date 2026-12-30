/* cf-test
purpose = "Reject a selected pair element conversion through a deleted default constructor."
clauses = ["over.ics.list", "pairs.pair"]
mode = "diagnose"
code = "E.overload.deleted"
*/
#include <utility>
struct V {
  V() = delete;
};
struct K {
  int n = 42;
};
using P = std::pair<K, V>;
int f(const P &) { return 1; }
int f(P &&) { return 42; }
int main() {
  K k;
  return f({k, {}}); // cf-fail
}
