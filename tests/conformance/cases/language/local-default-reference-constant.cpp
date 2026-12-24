/* cf-test
purpose = "Use a local reference bound to static storage as a constant reference."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "run"
result = 42
*/
int n = 40;
int update(int &value) { return value += 2; }
int main() {
  int &r = n;
  int update(int &x = r);
  return update() == 42 ? n : 1;
}
