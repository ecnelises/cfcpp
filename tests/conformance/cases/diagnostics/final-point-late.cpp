/* cf-test
purpose = "Direct use of a function specialization precedes a later explicit specialization."
clauses = ["temp.dep.candidate", "temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct S {};
template<class T> int read() { return 0; }
int get() { return read<S>(); }
template<> int read<S>() { return 42; } // cf-fail
int main() { return get(); }
