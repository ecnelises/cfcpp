/* cf-test
purpose = "A default may inspect the type and size of a local object and a parameter."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "run"
result = 42
*/
int f(int k, int y) { return k + y; }
int main() {
  int n;
  int f(int x = sizeof(n), int y = sizeof(x) + 34);
  return f();
}
