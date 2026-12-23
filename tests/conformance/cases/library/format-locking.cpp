/* cf-test
purpose = "Built-in library formatters declare their locking optimization."
clauses = ["format.formatter.locking", "format.formatter.spec"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <format>

struct X {};
static_assert(!std::enable_nonlocking_formatter_optimization<X>);
static_assert(std::enable_nonlocking_formatter_optimization<int>);
static_assert(std::enable_nonlocking_formatter_optimization<std::string>);
int main() { return 42; }
