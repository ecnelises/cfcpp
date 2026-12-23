/* cf-test
purpose = "Construct the by-value parameter once even if its type cannot move."
clauses = ["class.inhctor.init", "class.copy.elision"]
mode = "run"
result = 42
*/
struct Token {
  int n;
  Token(int v) : n(v) {}
  Token(const Token &) = delete;
  Token(Token &&) = delete;
};
struct Base {
  int n;
  Base(Token t) : n(t.n) {}
};
struct Child : Base {
  using Base::Base;
};
int main() {
  Child c(Token(42));
  return c.n;
}
