/* cf-test
purpose = "C++26 forwards the exception specification of member begin"
clauses = ["iterator.range"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <iterator>
struct C {
  int *begin() const noexcept { return nullptr; }
};
int main() {
  const C c{};
  return noexcept(std::begin(c)) ? 42 : 1;
}
