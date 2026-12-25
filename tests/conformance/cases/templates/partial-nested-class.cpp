/* cf-test
purpose = "Order partial specializations that repeat a function signature inside their template arguments."
clauses = ["temp.deduct.partial", "temp.deduct.type", "temp.spec.partial.order"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.deduct.partial", "temp.deduct.type", "temp.class.order"]
*/
template<class T, class U> struct Pick {};
template<class T> struct Pick<T, T> { static constexpr int n = 1; };
template<class R, class... A> struct Pick<R(A...), R(A...)> { static constexpr int n = 42; };
int main() { return Pick<int(int), int(int)>::n; }
