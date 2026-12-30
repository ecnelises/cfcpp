/* cf-test
purpose = "Preserve a closure type introduced by a lambda expression in decltype."
clauses = ["dcl.typedef", "temp.alias"]
mode = "run"
result = 42
*/
template<class T> using A = decltype([] { return 42; });
int main() { return A<int>{}(); }
