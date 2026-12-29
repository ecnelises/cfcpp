/* cf-test
purpose = "Keep template and function defaults from the first declaration."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
using I = int;
template<class U = int> I f(U u = 42);
template<class T> int f(T x) { return x; }
int main() { return f(); }
