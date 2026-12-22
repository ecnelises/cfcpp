/* cf-test
purpose = "A function parameter supplies the target pointer type for an overloaded argument"
clauses = ["over.over"]
mode = "run"
result = 42
*/
int f(int n) { return n; }
int f(bool) { return 0; }
int apply(int (*p)(int)) { return p(42); }
int main() { return apply(f); }
