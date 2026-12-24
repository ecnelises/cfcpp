/* cf-test
purpose = "Block static and thread storage are outside the automatic storage restriction of CWG 2346."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "run"
result = 42
*/
int add(int a, int &b) { return a + b++; }
int main() {
  static int counter = 18;
  thread_local int value = 3;
  int add(int a = value, int &b = counter);
  int first = add();
  return first + add() - 1;
}
