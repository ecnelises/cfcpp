/* cf-test
purpose = "Reject incomparable variable template restrictions on the final pointer."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "diagnose"
code = "E.template.ambiguous"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T, class U = T, class V = U *> inline constexpr int result = 0;
template<class T, class U> inline constexpr int result<T, U, T *> = 1;
template<class T, class U> inline constexpr int result<T, U> = 42;
int main() { return result<int>; } // cf-fail
