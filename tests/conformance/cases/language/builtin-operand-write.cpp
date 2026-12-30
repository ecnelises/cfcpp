/* cf-test
purpose = "Assign through the lvalue produced by indirection."
clauses = ["over.built", "expr.unary.op"]
mode = "run"
result = 42
*/
int n;
struct C {
  operator int *() const { return &n; }
};
int main() {
  *C{} = 42;
  return n;
}
