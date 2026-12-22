/* cf-test
purpose = "A const prefix operation can produce a new wrapped value"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
struct X {
  int n;
  constexpr int operator++() const { return n + 2; }
};
int main() { return (++std::cw<X{40}>).value; }
