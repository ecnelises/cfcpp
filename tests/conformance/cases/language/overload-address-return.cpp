/* cf-test
purpose = "The declared return type can supply a target pointer for an overload set"
clauses = ["over.over"]
mode = "run"
result = 42
*/
int f(int n) { return n; }
int f(bool) { return 0; }
using P = int (*)(int);
P get() { return f; }
int main() { return get()(42); }
