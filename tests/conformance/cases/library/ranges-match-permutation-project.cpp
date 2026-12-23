/* cf-test
purpose = "Compare projected multisets of unrelated record types."
clauses = ["alg.is.permutation"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
struct P {
  int a;
};
struct Q {
  int b;
};
int main() {
  P x[] = {{2}, {40}, {2}};
  Q y[] = {{2}, {2}, {40}};
  return std::ranges::is_permutation(x, y, {}, &P::a, &Q::b) ? 42 : 1;
}
