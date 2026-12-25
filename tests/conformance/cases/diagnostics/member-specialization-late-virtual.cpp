/* cf-test
purpose = "Diagnose a virtual member specialized after its direct use."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct A { virtual int f() const; };
int run() { A<int> value; return value.f(); }
template<> int A<int>::f() const { return 42; } // cf-fail
int main() { return run(); }
