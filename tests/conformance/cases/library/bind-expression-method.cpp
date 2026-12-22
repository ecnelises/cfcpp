/* cf-test
purpose = "A pointer to member function uses the selected argument as the implicit object"
clauses = ["func.bind.bind","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
struct X {
  int n;
  int sum(int m) const { return n + m; }
};
int main() { return std::bind(&X::sum, _2, _1)(2, X{40}); }
