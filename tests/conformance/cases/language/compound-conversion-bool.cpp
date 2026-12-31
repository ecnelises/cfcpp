/* cf-test
purpose = "Convert the arithmetic result to bool and narrow a separate byte update."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "run"
result = 42
*/
int main() {
  bool b = false;
  b += 2;
  unsigned char x = 255;
  x += 43;
  return b ? x : 0;
}
