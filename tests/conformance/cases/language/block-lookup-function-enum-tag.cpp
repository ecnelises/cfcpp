/* cf-test
purpose = "Introduce an enum tag after a block function."
clauses = ["basic.lookup.elab"]
mode = "run"
result = 42
*/
int main() {
  int F(int);
  enum F { ok };
  return 42;
}
