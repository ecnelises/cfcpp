/* cf-test
purpose = "A single void in a parameter list means zero parameters."
clauses = ["over.match.viable", "temp.deduct"]
mode = "run"
result = 42
*/
template<class T = int> T pick(void) { return 42; }
int main() { return pick(); }
