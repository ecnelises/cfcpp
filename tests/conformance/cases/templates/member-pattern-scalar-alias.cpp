/* cf-test
purpose = "Match a scalar alias to its underlying result."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
using I = int;
template<class T> I f(T);
template<class T> int f(T x) { return x; }
int main() { return f(42); }
