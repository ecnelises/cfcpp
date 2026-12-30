/* cf-test
purpose = "An empty parameter list declares a function even if another template could use a direct initializer."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "run"
result = 42
*/
template<class T> int f();
template<> int f<int>() { return 42; }
int main() { return f<int>(); }
