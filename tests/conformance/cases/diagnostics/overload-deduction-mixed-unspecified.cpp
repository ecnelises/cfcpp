/* cf-test
purpose = "Reject deduction solely from an overload set containing a template."
clauses = ["temp.deduct.type", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> T f(T x) { return x + 1; }
int f(int x) { return 0; }
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(f); } // cf-fail
