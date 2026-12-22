/* cf-test
purpose = "A moved-to any has the previous contained value"
clauses = ["any.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
int main() {
  std::any a = 42;
  std::any b = std::move(a);
  return std::any_cast<int>(b);
}
