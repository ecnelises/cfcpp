/* cf-test
purpose = "Corresponding template declarations cannot use different predicates."
clauses = ["dcl.contract.func", "temp.over.link"]
mode = "diagnose"
code = "E.contract.redeclaration"
years = [26]
*/
template <class T> int f(T n) pre(n > 0);
template <class U> int f(U i) pre(i >= 0) { return i; } // cf-fail
