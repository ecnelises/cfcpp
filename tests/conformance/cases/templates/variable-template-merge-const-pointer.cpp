/* cf-test
purpose = "A constexpr pointer is top-level const."
clauses = ["temp.decls", "dcl.constexpr"]
mode = "run"
result = 42
*/
int x = 42;
template<class T> extern T *const v;
template<class U> constexpr U *v = &x;
int main() { return *v<int>; }
