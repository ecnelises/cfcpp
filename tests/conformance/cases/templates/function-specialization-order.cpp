/* cf-test
purpose = "Order matching primary templates before selecting an explicit specialization"
clauses = ["temp.expl.spec", "temp.deduct.decl", "temp.func.order"]
mode = "run"
result = 42
*/
template<class T> int f(T) { return 1; }
template<class T> int f(T*) { return 2; }
template<> int f<>(int*) { return 42; }
int main() { int n = 0; return f(&n); }
