/* cf-test
purpose = "Select a reversed exact match over a direct conversion."
clauses = ["over.match.oper", "over.match.best"]
mode = "run"
result = 42
*/
struct Value {};
constexpr bool operator==(Value, long) { return false; }
constexpr bool operator==(int, Value) { return true; }
static_assert(Value{} == 1);
static_assert(!(Value{} != 1));
int main() { return 1 == Value{} ? 42 : 1; }
