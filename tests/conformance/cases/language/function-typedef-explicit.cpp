/* cf-test
purpose = "Substitute an explicit function type for a value parameter."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int Op(int);
template<class T> int call(T fn) { return fn(40); }
int plus(int n) { return n + 2; }
int main() { return call<Op>(plus); }
