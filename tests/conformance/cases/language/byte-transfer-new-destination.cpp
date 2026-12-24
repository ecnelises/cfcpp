/* cf-test
purpose = "Initialize dynamically allocated byte storage from an automatic byte."
clauses = ["basic.indet", "expr.new"]
mode = "run"
result = 42
hosted = true
*/
int main() {
  unsigned char x;
  auto p = new unsigned char(x);
  *p = 42;
  int v = *p;
  delete p;
  return v;
}
