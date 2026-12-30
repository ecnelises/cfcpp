/* cf-test
purpose = "A renamed definition supplies the value of a declared variable template."
clauses = ["basic.def.odr", "temp.decls"]
mode = "run"
result = 42
*/
template<class T> extern T v;
template<class U> U v = 42;
int main() { return v<int>; }
