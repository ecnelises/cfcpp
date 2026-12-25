/* cf-test
purpose = "An ordinary member of a specialized class cannot have an explicit specialization head."
clauses = ["temp.expl.spec", "class.mfct"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct X {};
template<> struct X<int> { static int f(); };
template<> int X<int>::f() { return 42; } // cf-fail
