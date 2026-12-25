/* cf-test
purpose = "Permit nested lambdas in default arguments that only use their own locals, static variables, and usable constant values."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "run"
result = 42
*/
int get(int y) { return y; }
int main() {
  static int s = 1;
  constexpr int k = 40;
  int get(int y = [](int a) {
    int local = a;
    return [local] { return local + s; }();
  }(1) + k);
  return get();
}
