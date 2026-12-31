/* cf-test
purpose = "Instantiating a templated parameter default still emits the selected runtime body."
clauses = ["temp.inst", "dcl.fct.default", "temp.point"]
mode = "run"
result = 42
*/
template<class T> int read() { return T::value; }
struct Forward;
template<class T> int use(int n = read<T>()) { return n; }
struct Forward { static constexpr int value = 42; };
int main() { return use<Forward>(); }
