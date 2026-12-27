/* cf-test
purpose = "Identify the referent of a reference concept argument across qualified and unqualified uses."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "run"
result = 42
*/
constexpr int a = 42;
template<class T, const int &V> concept Big = sizeof(T) > 0 && V > 0;
template<class T> concept A = Big<T, ::a> && true;
template<class T> requires Big<T, a> int pick(T) { return 0; }
template<class U> requires A<U> int pick(U) { return 42; }
int main() { return pick(0); }
