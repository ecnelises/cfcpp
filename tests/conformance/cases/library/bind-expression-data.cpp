/* cf-test
purpose = "A member pointer bind expression preserves an assignable reference"
clauses = ["func.bind.bind","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
struct X {
  int n;
};
int main() {
  X x{11};
  auto b = std::bind(&X::n, _1);
  b(x) = 42;
  return x.n;
}
