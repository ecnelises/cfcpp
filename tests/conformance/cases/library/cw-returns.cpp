/* cf-test
purpose = "A const-qualified user-defined compound assignment can return a structural constant"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
struct X {
  int n;
  constexpr int operator+=(int i) const { return n + i; }
  constexpr int operator++() const { return n + 2; }
};
int main() { return (std::cw<X{40}> += std::cw<2>).value; }
