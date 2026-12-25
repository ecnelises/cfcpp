/* cf-test
purpose = "A member specialization must match the object parameter's cv-qualification."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct A { int f() { return 17; } };
template<> int A<int>::f() const { return 42; } // cf-fail
int main() { return A<int>{}.f(); }
