/* cf-test
purpose = "A losing function template can have an ill-formed dependent exception specification."
clauses = ["temp.inst","except.spec"]
mode = "run"
result = 42
hosted = false
*/
template <class T> int f(T) noexcept(T::missing);
int f(int n) { return n; }
int main() { return f(42); }
