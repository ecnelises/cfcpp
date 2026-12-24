/* cf-test
purpose = "Follow both possible results of a conditional and its comma operand in a default."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "run"
result = 42
*/
int f(int n) { return n; }
bool choose = true;
int main() {
  const int x = 42;
  constexpr int y = 0;
  int f(int n = (choose ? (1, x) : y));
  return f();
}
