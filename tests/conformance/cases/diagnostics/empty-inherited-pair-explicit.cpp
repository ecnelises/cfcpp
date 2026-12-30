/* cf-test
purpose = "Reject a pair element requiring an explicit default constructor in copy-list-initialization."
clauses = ["over.ics.list", "pairs.pair"]
mode = "diagnose"
code = "E.init.explicit"
*/
#include <utility>
struct V {
  explicit V() = default;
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
