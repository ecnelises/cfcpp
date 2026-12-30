/* cf-test
purpose = "Use an unscoped enumeration through its tag and alias."
clauses = ["dcl.enum"]
mode = "run"
result = 42
*/
using A = enum E { a = 41, b };
int main() {
  E e = A::b;
  return int(e);
}
