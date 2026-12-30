/* cf-test
purpose = "Since C++23 a default template argument lets the forwarding pair constructor move an element initialized from an empty list."
clauses = ["over.ics.list", "pairs.pair"]
[cxx20]
mode = "diagnose"
code = "E.overload.none"
[cxx23]
mode = "run"
result = 42
[cxx26]
mode = "run"
result = 42
*/
#include <utility>
struct V {
  V() = default;
  V(const V &) = delete;
  V(V &&) = default;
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
