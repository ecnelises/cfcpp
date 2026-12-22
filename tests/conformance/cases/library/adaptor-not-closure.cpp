/* cf-test
purpose = "The C++26 target may be a captureless lambda value"
clauses = ["func.not.fn"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
int main() {
  auto f = std::not_fn<[](int n) { return n > 5; }>();
  return f(4) ? 42 : 0;
}
