/* cf-test
purpose = "Order a variable specialization with multiple wrapper defaults."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T> struct Wrap {};
template<class T, class U = Wrap<T>, class V = Wrap<U>>
inline constexpr int result = 0;
template<class T, class U> inline constexpr int result<T, U, Wrap<Wrap<T>>> = 1;
template<class T> inline constexpr int result<T> = 42;
int main() { return result<int>; }
