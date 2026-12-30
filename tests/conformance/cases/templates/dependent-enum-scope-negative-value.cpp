/* cf-test
purpose = "Preserve a negative enumerator during substitution."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
enum class E : int { v = -42 };
template<class T> int f() { return -int(T::v); }
int main() { return f<E>(); }
