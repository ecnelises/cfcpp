/* cf-test
purpose = "Form an empty parameter list from a nondependent call expression."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
void foo();
template<class T = int> int f(decltype(foo())) { return T(42); }
int main() { return f(); }
