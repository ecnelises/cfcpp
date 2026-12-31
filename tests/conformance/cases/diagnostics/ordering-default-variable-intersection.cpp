/* cf-test
purpose = "Reject incomparable pointer relations nested in variable specializations."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "diagnose"
code = "E.template.ambiguous"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class...> inline constexpr int result = 0;
template<class T, class U> inline constexpr int result<Box<T, U, T *>> = 1;
template<class T, class U> inline constexpr int result<Box<T, U>> = 42;
int main() { return result<Box<int>>; } // cf-fail
