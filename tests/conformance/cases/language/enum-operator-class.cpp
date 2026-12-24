/* cf-test
purpose = "Prefer a built-in enum comparison over a converting constructor found by ADL."
clauses = ["over.match.oper", "over.built", "over.match.best"]
mode = "run"
result = 42
*/
struct A {
  enum class Key { foo, bar };
  A(Key) {}
  friend bool operator==(const A &, Key) { return false; }
};
int main() { return A::Key::bar == A::Key::bar ? 42 : 1; }
