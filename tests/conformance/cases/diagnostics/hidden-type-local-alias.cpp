/* cf-test
purpose = "A block variable may hide the name used in a new alias declaration."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
*/
using M = int;
int f() {
  int M = 42;
  using A = M; // cf-fail
  return M;
}
int main() { return f(); }
