/* cf-test
purpose = "Reject a partial specialization of an operator function template."
clauses = ["temp.expl.spec", "temp.decls"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct X {};
template<class T> int operator+(X, T) { return 1; }
template<class U> int operator+ <U *>(X, U *) { return 42; } // cf-fail
int main() { return X{} + 1; }
