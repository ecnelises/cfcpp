/* cf-test
purpose = "Recover the object after changing the pointee type and back."
clauses = ["expr.cast", "expr.reinterpret.cast"]
mode = "run"
result = 42
*/
int x = 42;
using Q = double *;
int main() { return *(int *)Q(&x); }
