/* cf-test
purpose = "Bind an rvalue reference to a function."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int Op(int);
int plus(int n) { return n + 2; }
int main() {
  Op &&r = plus;
  return r(40);
}
