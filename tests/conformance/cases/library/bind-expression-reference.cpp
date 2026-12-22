/* cf-test
purpose = "A reference wrapper forwards a mutable reference to the original object"
clauses = ["func.bind.bind","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
void add(int &x, int n) { x += n; }
int main() {
  int x = 2;
  auto g = std::bind(add, std::ref(x), _1);
  g(40);
  return x;
}
