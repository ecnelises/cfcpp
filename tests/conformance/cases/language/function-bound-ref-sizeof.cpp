/* cf-test
purpose = "A call in sizeof does not require the selected definition."
clauses = ["over.over", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> T f() { return T::bad; }
using F = int (&)();
int main() { return sizeof(static_cast<F>(f)()) == sizeof(int) ? 42 : 0; }
