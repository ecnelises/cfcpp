/* cf-test
purpose = "Check an ordinary member body in an unused specialization."
clauses = ["temp.expl.spec", "class.mfct"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct X {};
template<> struct X<int> {
    int f() { return missing; } // cf-fail
};
