/* cf-test
purpose = "Use a function pointer parameter as the target of a nullary function template."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class T> T build() { return T(42); }
int apply(int (*p)()) { return p(); }
int main() { return apply(build); }
