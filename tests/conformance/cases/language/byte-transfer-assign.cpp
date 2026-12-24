/* cf-test
purpose = "Assign an uninitialized byte before overwriting it."
clauses = ["basic.indet", "conv.lval"]
mode = "run"
result = 42
*/
int main() {
  unsigned char x;
  unsigned char a = 1;
  a = x;
  a = 42;
  return a;
}
