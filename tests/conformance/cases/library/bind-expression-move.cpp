/* cf-test
purpose = "A binder may own a move-only bound argument and supply it as an lvalue"
clauses = ["func.bind.bind","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
#include <memory>
int consume(std::unique_ptr<int> &p) { return *p; }
int main() { return std::bind(consume, std::make_unique<int>(42))(); }
