/* cf-test
purpose = "Suffix binding leaves the first parameter for the call"
clauses = ["func.bind.partial","func.require"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
int pair(int x, int y) { return x * 10 + y; }
int main() {
  auto f = std::bind_back(pair, 2);
  return f(4);
}
