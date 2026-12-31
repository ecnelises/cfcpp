/* cf-test
purpose = "Match repeated parameters in an inner pointer pattern."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class...> inline constexpr int result = 0;
template<class T, class U> inline constexpr int result<Box<T, U, U *>> = 1;
template<class T> inline constexpr int result<Box<T>> = 42;
int main() { return result<Box<int>>; }
