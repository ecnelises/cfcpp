/* cf-test
purpose = "Leave an unused dependent declaration uninstantiated."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<class T> constexpr T x;
int main() { return 42; }
