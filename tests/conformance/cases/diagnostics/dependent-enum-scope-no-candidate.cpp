/* cf-test
purpose = "Reject a call when the default names a missing enumerator and no overload remains."
clauses = ["temp.deduct"]
mode = "diagnose"
code = "E.overload.none"
*/
enum class F { mark = 42 };
template<class T, class = decltype(T::x)> int f(T) { return 42; }
int main() { return f(F::mark); } // cf-fail
