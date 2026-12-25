/* cf-test
purpose = "Partial ordering applies when a target function type matches both templates."
clauses = ["over.over", "temp.deduct.partial", "temp.func.order"]
mode = "run"
result = 42
*/
template<class T> int get(T) { return 0; }
template<class T> int get(T*) { return 42; }
int main() { int (*p)(int*) = &get; return p(nullptr); }
