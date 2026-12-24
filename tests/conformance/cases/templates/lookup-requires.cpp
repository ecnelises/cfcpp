/* cf-test
purpose = "An unavailable dependent call makes a requirement false even when a later declaration matches"
clauses = ["temp.dep.candidate", "expr.prim.req"]
mode = "run"
result = 42
*/
template <class T> requires requires(T x) { late(x); }
int test(T) { return 0; }
int test(...) { return 42; }
int late(int);
int main() { return test(1); }
