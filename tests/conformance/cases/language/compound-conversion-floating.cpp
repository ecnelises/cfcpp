/* cf-test
purpose = "Keep a floating-point lvalue through addition and multiplication."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "run"
result = 42
*/
struct V {
  double d = 20.5;
  operator double &() { return d; }
};
int main() {
  V v;
  v += 0.5;
  v *= 2;
  return static_cast<int>(v.d);
}
