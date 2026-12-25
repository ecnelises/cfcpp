/* cf-test
purpose = "Keep a candidate with a default argument on a prior declaration."
clauses = ["over.match.viable", "temp.deduct", "dcl.fct.default"]
mode = "run"
result = 42
*/
template<class T> int pick(T n, int extra = 2);
template<class Value> int pick(Value n, int extra) { return n + extra; }
int main() { return pick(40); }
