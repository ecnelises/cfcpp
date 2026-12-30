/* cf-test
purpose = "Defer diagnostics on unused default member initializers."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
struct A {
  const int &r = 42;
};
int main() { return sizeof(A) > 0 ? 42 : 1; }
