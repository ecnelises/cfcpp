/* cf-test
purpose = "Export the address of an array element in a materialized object."
clauses = ["class.temporary", "expr.const"]
mode = "run"
result = 42
*/
struct A {
  int a[2];
};
constexpr const int &v = A{{1, 42}}.a[1];
int main() { return v; }
