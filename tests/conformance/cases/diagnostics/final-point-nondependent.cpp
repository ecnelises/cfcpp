/* cf-test
purpose = "A later declaration cannot repair a missing non-dependent call."
clauses = ["temp.dep.candidate", "temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct S {};
template<class T> int f(T t) { return step(1); } // cf-fail
int get() { return f(S{}); }
int step(int) { return 42; }
int main() { return get(); }
