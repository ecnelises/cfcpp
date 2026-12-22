/* cf-test
purpose = "Reusing a placeholder allows one argument to supply two operands"
clauses = ["func.bind.bind","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
int add(int x, int y) { return x + y; }
int main() { return std::bind(add, _1, _1)(21); }
