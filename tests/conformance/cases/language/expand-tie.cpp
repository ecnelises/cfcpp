/* cf-test
purpose = "An rvalue tuple can still contain an lvalue reference"
clauses = ["stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
#include <tuple>
int main() {
  int x = 1;
  template for (auto &&e : std::tie(x)) { e = 42; }
  return x;
}
