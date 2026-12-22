/* cf-test
purpose = "A structural lambda template argument supports partial application"
clauses = ["func.bind.partial","func.require"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
int main() {
  return std::bind_back<[](int x, int y) { return x - y; }>(3)(45);
}
