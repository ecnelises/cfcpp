/* cf-test
purpose = "A discarded overload does not instantiate a dependent precondition."
clauses = ["dcl.contract.func", "temp.inst"]
mode = "run"
result = 42
years = [26]
*/
template <class T> bool f(T n) pre(n.check()) { return false; }
bool f(int) { return true; }
int main() { return f(0) ? 42 : 0; }
