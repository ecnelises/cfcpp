/* cf-test
purpose = "A static assertion in a full specialization is checked at its definition."
clauses = ["temp.expl.spec", "dcl.pre"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> struct X {};
template<> struct X<int> {
    static_assert(false); // cf-fail
};
