/* cf-test
purpose = "An increment on a temporary object selects an initializer and evaluates its operand once."
clauses = ["dcl.ambig.res", "dcl.init", "expr.type.conv"]
mode = "run"
result = 42
*/
struct X {
  int x;
  explicit X(int n) : x(n) {}
  int operator++(int) { return x + 2; }
};
int main() {
  int n = 40;
  int v(X(n)++);
  return v;
}
