/* cf-test
purpose = "Pass a function through a second typedef and a pointer."
clauses = ["dcl.typedef"]
mode = "run"
result = 42
*/
typedef int Op(int);
typedef Op Alias;
int plus(int n) { return n + 2; }
int main() {
  Alias *f = plus;
  return f(40);
}
