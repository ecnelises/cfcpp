/* cf-test
purpose = "A defaulted parameter followed by an empty pack is viable."
clauses = ["over.match.viable", "temp.deduct", "dcl.fct.default"]
mode = "run"
result = 42
*/
template<class T, class... Rest>
int pick(T n, int extra = 2, Rest...) { return n + extra; }
int main() { return pick(40); }
