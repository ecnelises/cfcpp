/* cf-test
purpose = "Adjust the receiver before invoking an inherited reference conversion."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "run"
result = 42
*/
struct V {
  int x = 40;
  operator int &() { return x; }
};
struct W {
  int y = 1;
};
struct X : W, V {};
int main() {
  X x;
  x += 2;
  return x.x;
}
