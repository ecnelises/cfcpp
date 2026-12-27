/* cf-test
purpose = "Extend reference member temporaries through nested braced aggregates and arrays until the containing object leaves scope."
clauses = ["dcl.init.aggr", "class.temporary", "class.dtor"]
mode = "run"
result = 42
*/
int order;
struct Token {
  int n;
  ~Token() { order = order * 10 + n; }
};
struct View { const Token &token; };
struct Nested { View view; };
int main() {
  {
    Nested one{{Token{1}}};
    if (order) return 1;
    {
      View two[2]{{Token{2}}, {Token{3}}};
      if (order || two[1].token.n != 3) return 2;
    }
    if (order != 32 || one.view.token.n != 1) return 3;
  }
  return order == 321 ? 42 : 4;
}
