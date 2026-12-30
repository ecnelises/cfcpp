/* cf-test
purpose = "Preserve an ordinary overload visible at template definition."
clauses = ["temp.dep.candidate", "temp.res"]
mode = "run"
result = 42
*/
int step(long) { return 42; }
template<class T> int f(T t) { return step(t); }
int get() { return f(1); }
int step(int) { return 0; }
int main() { return get(); }
