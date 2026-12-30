/* cf-test
purpose = "Retain the outer template chosen before a more specialized overload was declared."
clauses = ["temp.dep.candidate", "temp.func.order"]
mode = "run"
result = 42
*/
template<class T> int f(T t) { return 42; }
int get() { return f((int *)0); }
template<class T> int f(T *) { return 0; }
int main() { return get(); }
