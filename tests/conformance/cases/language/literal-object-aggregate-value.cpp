/* cf-test
purpose = "Use an explicit value to initialize an aggregate subobject."
clauses = ["basic.types"]
mode = "run"
result = 42
*/
struct X {
  int n;
};
constexpr X v{42};
int main() { return v.n; }
