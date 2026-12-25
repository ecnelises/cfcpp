/* cf-test
purpose = "A default argument of an ordinary member is checked even in an unused specialization."
clauses = ["temp.expl.spec", "dcl.fct.default"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct X {};
template<> struct X<int> {
    int f(int k = missing); // cf-fail
};
