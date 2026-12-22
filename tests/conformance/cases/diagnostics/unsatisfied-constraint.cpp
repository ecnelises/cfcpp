/* cf-test
purpose = "A call with no overload satisfying its constraints is ill-formed."
clauses = ["temp.constr"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> requires (sizeof(T) == 1)
int constrained(T x) { return 0; }
int bad() { return constrained(42LL); } // cf-fail
