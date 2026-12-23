/* cf-test
purpose = "A comparison operand in an explicit function template argument stays grouped"
clauses = ["temp.names","temp.arg"]
mode = "run"
result = 42
hosted = false
*/
template <bool C, class T> constexpr int f(T t) { return C ? t : 0; }
int main() { return f<(1 < 2), int>(42); }
