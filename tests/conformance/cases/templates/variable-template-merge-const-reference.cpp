/* cf-test
purpose = "A constexpr reference does not add const to its referent."
clauses = ["temp.decls", "dcl.constexpr"]
mode = "run"
result = 42
*/
int x = 42;
template<class T> extern T &v;
template<class U> constexpr U &v = x;
int main() { return v<int>; }
