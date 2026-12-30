/* cf-test
purpose = "A definition initializes a dependent pointer."
clauses = ["temp.decls", "dcl.ptr"]
mode = "run"
result = 42
*/
int x = 42;
template<class T> extern T *v;
template<class U> U *v = &x;
int main() { return *v<int>; }
