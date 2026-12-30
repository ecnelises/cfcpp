/* cf-test
purpose = "A later declaration cannot participate through a fundamental argument."
clauses = ["temp.dep.candidate", "basic.lookup.argdep"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int f(T t) { return step(t); } // cf-fail
int get() { return f(1); }
int step(int) { return 42; }
int main() { return get(); }
