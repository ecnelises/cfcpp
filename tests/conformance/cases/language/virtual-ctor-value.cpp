/* cf-test
purpose = "Destroy a nontrivial by-value parameter once for each constructor call."
clauses = ["class.mi", "class.base.init", "expr.call"]
mode = "run"
result = 42
*/
int alive;
struct Token {
  int value;
  Token(int n) : value(n) { ++alive; }
  Token(const Token &r) : value(r.value) { ++alive; }
  ~Token() { --alive; }
};
struct Base {
  int value;
};
struct Arm : virtual Base {
  int y;
  Arm(Token t) : Base{t.value}, y(value + t.value) {}
};
struct Top : Arm {
  int pad[4]{};
  Top() : Base{31}, Arm(Token(3)) {}
};
int main() {
  Arm a(Token(4));
  Top b;
  if (alive != 0)
    return 1;
  return a.y + b.y;
}
