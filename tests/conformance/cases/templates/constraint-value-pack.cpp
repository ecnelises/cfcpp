/* cf-test
purpose = "Compare corresponding converted values of a concept parameter pack."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "run"
result = 42
*/
template<class T, long... V> concept All = (sizeof(T) > 0 && ((V > 0) && ...));
template<class T> concept More = All<T, 1, 0x2, 1 + 2> && true;
template<class T> requires All<T, 1, 2, 3> int pick(T) { return 0; }
template<class U> requires More<U> int pick(U) { return 42; }
int main() { return pick(0); }
