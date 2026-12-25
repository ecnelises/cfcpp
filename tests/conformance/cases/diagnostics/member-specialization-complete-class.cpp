/* cf-test
purpose = "A member of a fully specialized class needs an ordinary member definition."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct A { int f() { return 17; } };
template<> struct A<int> { int f(); };
template<> int A<int>::f() { return 42; } // cf-fail
int main() { return A<int>{}.f(); }
