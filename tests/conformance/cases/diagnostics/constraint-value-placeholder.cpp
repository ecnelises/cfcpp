/* cf-test
purpose = "Keep deduced signed and unsigned argument types distinct during constraint ordering."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T, auto I> concept Test = (sizeof(T) > 1 || I - 2 < 0);
template<class T> requires Test<T, 1> int pick(T);
template<class U> requires (Test<U, 1u> && true) int pick(U);
int main() { return pick(0); } // cf-fail
