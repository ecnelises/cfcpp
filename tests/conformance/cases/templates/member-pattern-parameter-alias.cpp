/* cf-test
purpose = "Match a scalar alias to its underlying parameter."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
using I = int;
template<class T> int f(I, T);
template<class T> int f(int n, T x) { return n + x; }
int main() { return f(40, 2); }
