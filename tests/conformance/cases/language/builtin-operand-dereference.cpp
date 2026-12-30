/* cf-test
purpose = "Dereference a pointer obtained from an implicit conversion."
clauses = ["over.built", "expr.unary.op"]
mode = "run"
result = 42
*/
int n = 42;
struct C {
  operator int *() const { return &n; }
};
int main() { return *C{}; }
