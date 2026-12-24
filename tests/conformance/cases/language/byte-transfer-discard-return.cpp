/* cf-test
purpose = "Discard a function result initialized by an uninitialized byte."
clauses = ["basic.indet", "stmt.return"]
mode = "run"
result = 42
*/
unsigned char f(unsigned char x) { return x; }
int main() {
  unsigned char x;
  f(x);
  return 42;
}
