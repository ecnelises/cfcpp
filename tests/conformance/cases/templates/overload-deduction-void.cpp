/* cf-test
purpose = "Match a function with an empty void parameter list."
clauses = ["temp.deduct.type", "dcl.fct"]
mode = "run"
result = 42
*/
int f() { return 42; }
char f(int);
template<class T> int g(T (*p)(void)) { return p(); }
int main() { return g(f); }
