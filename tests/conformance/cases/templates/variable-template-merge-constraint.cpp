/* cf-test
purpose = "Equivalent constraints merge when the names of parameters change."
clauses = ["temp.param", "temp.constr.decl"]
mode = "run"
result = 42
*/
template<class T>
  requires(sizeof(T) > 0)
extern int v;
template<class U>
  requires(sizeof(U) > 0)
int v = 42;
int main() { return v<int>; }
