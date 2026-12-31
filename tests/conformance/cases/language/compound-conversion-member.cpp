/* cf-test
purpose = "Let a better member candidate beat the built-in assignment."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "run"
result = 42
*/
struct V {
  int n = 0;
  operator int &() { return n; }
  int operator+=(int) { return 42; }
};
int main() {
  V v;
  return v += 1;
}
