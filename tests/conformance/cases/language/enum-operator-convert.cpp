/* cf-test
purpose = "Consider both orientations of a user overload and the exact built-in enum comparison."
clauses = ["over.match.oper", "over.built", "over.match.best"]
mode = "run"
result = 42
*/
enum class Key { a, b };
struct A {
  A(Key) {}
};
bool operator==(A, Key) { return false; }
int main() { return Key::a == Key::a ? 42 : 1; }
