/* cf-test
purpose = "A constrained specialization keeps its own definition."
clauses = ["temp.spec", "temp.constr.decl"]
mode = "run"
result = 42
*/
template<class T> int v = 0;
template<class T>
  requires(sizeof(T) > 1)
extern int v<T *>;
template<class T>
  requires(sizeof(T) > 1)
int v<T *> = 42;
int main() { return v<int *>; }
