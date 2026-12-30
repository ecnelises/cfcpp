/* cf-test
purpose = "An alias template naming its argument denotes the definition's type."
clauses = ["temp.decls", "temp.alias"]
mode = "run"
result = 42
*/
template<class T> using U = T;
template<class T> extern U<T> v;
template<class T> T v = 42;
int main() { return v<int>; }
