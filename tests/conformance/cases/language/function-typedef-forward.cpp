/* cf-test
purpose = "Call a function before its later definition."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int Op(int);
Op plus;
int main() { return plus(40); }
int plus(int n) { return n + 2; }
