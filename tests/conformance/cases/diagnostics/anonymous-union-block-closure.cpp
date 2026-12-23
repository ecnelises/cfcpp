/* cf-test
purpose = "Apply the closure restriction to a block-scope anonymous union."
clauses = ["class.union.anon"]
mode = "diagnose"
code = "E.union.anonymous"
*/
int main() {
  union {
    int i = [] { return 42; }(); // cf-fail
    long l;
  };
  return i;
}
