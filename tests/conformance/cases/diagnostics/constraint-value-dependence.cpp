/* cf-test
purpose = "Do not substitute the current call type into a dependent mapping during ordering."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T, int I> concept Big = (sizeof(T) == I);
template<class T> requires Big<T, sizeof(T)> int pick(T);
template<class U> requires (Big<U, sizeof(int)> && true) int pick(U);
int main() { return pick(0); } // cf-fail
