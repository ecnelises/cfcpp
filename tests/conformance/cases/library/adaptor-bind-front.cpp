/* cf-test
purpose = "Prefix binding leaves the final parameter for the call"
clauses = ["func.bind.partial","func.require"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["func.bind.front","func.require"]
*/
#include <functional>
int pair(int x, int y) { return x * 10 + y; }
int main() {
  auto f = std::bind_front(pair, 4);
  return f(2);
}
