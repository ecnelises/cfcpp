/* cf-test
purpose = "Select a function specialization with a reference cast."
clauses = ["over.over"]
mode = "run"
result = 42
*/
template<class T> T f() { return 42; }
using F = int (&)();
int main() { return static_cast<F>(f)(); }
