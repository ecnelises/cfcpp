/* cf-test
purpose = "A direct call to an undefined member precedes a late specialization."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct A { int f() const; };
int run() { A<int> value; return value.f(); }
template<> int A<int>::f() const { return 42; } // cf-fail
int main() { return run(); }
