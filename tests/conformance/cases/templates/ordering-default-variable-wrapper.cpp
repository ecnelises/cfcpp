/* cf-test
purpose = "Match an inner abbreviation while completing outer variable arguments."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T> struct Wrap {};
template<class T, class U = T, class V = U *> struct Box {};
template<class T, class U = T, class V = U *> inline constexpr int result = 0;
template<class T, class U, class V>
inline constexpr int result<Wrap<Box<T, U, V>>> = 1;
template<class T> inline constexpr int result<Wrap<Box<T>>> = 42;
int main() { return result<Wrap<Box<int>>>; }
