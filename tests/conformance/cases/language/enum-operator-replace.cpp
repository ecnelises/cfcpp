/* cf-test
purpose = "An ordinary exact comparison replaces the corresponding built-in candidate."
clauses = ["over.match.oper", "over.built", "over.match.best"]
mode = "run"
result = 42
*/
enum class Key { a, b };
bool operator==(Key, Key) { return false; }
int main() { return !(Key::a == Key::a) ? 42 : 1; }
