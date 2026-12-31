/* cf-test
purpose = "Apply the default list of a variable template before deduction."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T, class U = T, class V = U *> inline constexpr int result = 0;
template<class T, class U> inline constexpr int result<T, U> = 1;
template<class T> inline constexpr int result<T> = 42;
int main() { return result<int>; }
