/* cf-test
purpose = "The definition binds a previously declared reference."
clauses = ["temp.decls", "dcl.ref"]
mode = "run"
result = 42
*/
int x = 42;
template<class T> extern T &v;
template<class U> U &v = x;
int main() { return v<int>; }
