/* cf-test
purpose = "Reject an overloaded address for a function reference parameter."
clauses = ["temp.deduct.call", "dcl.init.ref"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T> int g(T (&p)(T)) { return p(41); }
int main() { return g(&f); } // cf-fail
