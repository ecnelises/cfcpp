/* cf-test
purpose = "Match an operator function to its operator symbol"
clauses = ["meta.reflection.operators"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {
  int operator+(int) const { return 42; }
};
static_assert(is_operator_function(^^X::operator+));
static_assert(operator_of(^^X::operator+) == op_plus);
static_assert(symbol_of(op_plus) == "+");
int main() { return 42; }
