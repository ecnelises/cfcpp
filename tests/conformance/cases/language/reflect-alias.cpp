/* cf-test
purpose = "Only a simple alias name reflects the alias itself"
clauses = ["expr.reflect", "basic.splice"]
mode = "run"
result = 42
years = [26]
*/
using A = int;
static_assert(^^A != ^^int);
static_assert(^^A * == ^^int *);
int main() { return 42; }
