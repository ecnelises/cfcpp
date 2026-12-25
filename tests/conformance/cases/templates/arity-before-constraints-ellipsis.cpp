/* cf-test
purpose = "A C-style ellipsis accepts arguments beyond the fixed prefix."
clauses = ["over.match.viable", "temp.deduct"]
mode = "run"
result = 42
*/
template<class T> int pick(T n, ...) { return n; }
int main() { return pick(42, 8, 3); }
