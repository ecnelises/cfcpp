/* cf-test
purpose = "A viable candidate still checks its constraints when the remaining argument has a default."
clauses = ["over.match.viable", "temp.deduct", "temp.constr.constr"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> requires (sizeof(T) > 8)
int pick(T a, int n = 2) { return n; }
int main() { return pick(40); } // cf-fail
