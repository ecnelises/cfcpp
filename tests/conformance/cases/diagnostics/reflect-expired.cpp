/* cf-test
purpose = "Reject an expired automatic local returned from a consteval call"
clauses = ["meta.reflection.queries", "basic.life"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval auto f() {
  constexpr int x = 42;
  return ^^x;
}
constexpr auto a = constant_of(f()); // cf-fail

int main() { return 42; }
