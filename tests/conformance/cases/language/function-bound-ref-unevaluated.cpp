/* cf-test
purpose = "A reference cast in decltype does not require the function body."
clauses = ["over.over", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> T f() { return T::bad; }
using F = int (&)();
using R = decltype(static_cast<F>(f));
int main() { return 42; }
