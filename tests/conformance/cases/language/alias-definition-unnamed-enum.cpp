/* cf-test
purpose = "Name an unnamed enumeration by its alias."
clauses = ["dcl.enum"]
mode = "run"
result = 42
*/
using A = enum { a = 41, b };
int main() {
  A v = b;
  return int(v);
}
