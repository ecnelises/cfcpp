/* cf-test
purpose = "A rewritten non-template equality suppresses the exact built-in inequality."
clauses = ["over.match.oper", "over.built", "over.match.best"]
mode = "run"
result = 42
*/
enum class Item { a, b };
constexpr bool operator==(Item a, Item b) { return true; }
static_assert(!(Item::a != Item::b));
int main() { return 42; }
