/* cf-test
purpose = "Keep the assignment result writable through a second update."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "run"
result = 42
*/
struct V {
  int x = 40;
  operator int &() { return x; }
};
int main() {
  V v;
  (v += 1) += 1;
  return v.x;
}
