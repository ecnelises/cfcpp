/* cf-test
purpose = "Reject deduction of an unconstrained type from an overloaded address."
clauses = ["temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T> int g(T p) { return p(41); }
int main() { return g(&f); } // cf-fail
