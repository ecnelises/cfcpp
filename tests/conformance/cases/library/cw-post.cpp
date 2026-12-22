/* cf-test
purpose = "A const postfix operation selects its integer marker overload"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
struct X {
  int n;
  constexpr int operator++(int) const { return n + 2; }
};
int main() { return (std::cw<X{40}> ++).value; }
