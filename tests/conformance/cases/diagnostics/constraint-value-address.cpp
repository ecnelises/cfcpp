/* cf-test
purpose = "Two different addresses in mappings of the same atomic constraint remain distinct."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
int a, b;
template<class T, int *P> concept Test = (P == &a || sizeof(T) > 1);
template<class T> requires Test<T, &a> int pick(T);
template<class U> requires (Test<U, &b> && true) int pick(U);
int main() { return pick(0); } // cf-fail
