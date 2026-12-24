/* cf-test
purpose = "Convert to another unsigned ordinary character type with the same representation."
clauses = ["basic.indet", "expr.static.cast"]
mode = "run"
result = 42
*/
int main() {
  unsigned char x;
  unsigned char y = static_cast<unsigned char>(x);
  y = 42;
  return y;
}
