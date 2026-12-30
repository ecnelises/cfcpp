/* cf-test
purpose = "Keep a distinct namespace-local tm overload separate from the global tag."
clauses = ["ctime.syn", "over.match"]
mode = "run"
result = 42
*/
#include <time.h>
#include <ctime>
namespace N {
struct tm {
  int x;
};
int f(std::tm t) { return t.tm_sec; }
int f(tm t) { return t.x; }
} // namespace N
int main() {
  ::tm t{};
  t.tm_sec = 40;
  return N::f(t) + N::f(N::tm{2});
}
