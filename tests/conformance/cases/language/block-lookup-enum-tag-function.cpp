/* cf-test
purpose = "Allow an enum tag and a function to coexist."
clauses = ["basic.lookup.elab"]
mode = "run"
result = 42
*/
int main() {
  enum F { ok };
  int F(int);
  return 42;
}
