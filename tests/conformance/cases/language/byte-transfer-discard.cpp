/* cf-test
purpose = "Explicitly discard an uninitialized byte prvalue."
clauses = ["basic.indet", "expr.static.cast"]
mode = "run"
result = 42
*/
int main() {
  unsigned char x;
  static_cast<void>(static_cast<unsigned char>(x));
  return 42;
}
