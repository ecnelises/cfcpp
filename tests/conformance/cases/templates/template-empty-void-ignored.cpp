/* cf-test
purpose = "Use an alias template that ignores its type argument."
clauses = ["temp.alias", "dcl.fct"]
mode = "run"
result = 42
*/
template<class...> using V = void;
template<class T> int f(V<T>) { return 42; }
int main() { return f<int>(); }
