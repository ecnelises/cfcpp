/* cf-test
purpose = "Allow an object to hide an enum tag."
clauses = ["basic.lookup.elab"]
mode = "run"
result = 42
*/
int main() {
  enum F { ok };
  int F = 42;
  return 42;
}
