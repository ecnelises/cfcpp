/* cf-test
purpose = "A temporary directly bound to a reference member by parentheses dies at the end of the full-expression."
clauses = ["dcl.init", "class.temporary"]
mode = "run"
result = 42
*/
int gone;
struct Token { ~Token() { ++gone; } };
struct View { const Token &token; };
int main() {
  {
    View first(Token{});
    if (gone != 1) return 1;
    const View &second = View(Token{});
    if (gone != 2) return 2;
    View kept{Token{}};
    if (gone != 2) return 3;
  }
  return gone + 39;
}
