/* cf-test
purpose = "Adjust a function parameter to a function pointer."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int Op(int);
int call(Op fn) { return fn(40); }
int plus(int n) { return n + 2; }
int main() { return call(plus); }
