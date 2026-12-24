/* cf-test
purpose = "Use the operator following a functional conversion to distinguish an initializer."
clauses = ["dcl.ambig.res", "dcl.init", "expr.type.conv"]
mode = "run"
result = 42
*/
struct X {
  int x;
  explicit X(unsigned n) : x(int(n)) {}
};
int check(int i) {
  X result(unsigned(i) & 63);
  return result.x;
}
int main() { return check(106); }
