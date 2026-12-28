/* cf-test
purpose = "Keep the empty virtual base distinct from a same-type member of another virtual base."
clauses = ["class.mi", "intro.object", "expr.eq"]
mode = "run"
result = 42
*/
struct Token {};
struct State {
  Token member;
};
struct Owner : virtual Token, virtual State {
  int value = 42;
};
int main() {
  Owner o;
  Token *p = &o;
  return p != &o.member ? o.value : 1;
}
