/* cf-test
purpose = "A qualified typename-specifier declares the type of a constant template parameter"
clauses = ["temp.param", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<class T> struct Select { using type = int; };
template<class T, typename Select<T>::type N = 40>
int f(T i) { return N + i; }
int main() { return f(0) + f<int, 2>(0); }
