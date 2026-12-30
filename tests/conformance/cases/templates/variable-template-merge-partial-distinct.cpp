/* cf-test
purpose = "Distinct constrained and unconstrained partials participate in ordering."
clauses = ["temp.spec", "temp.constr"]
mode = "run"
result = 42
*/
template<class T> int v = 0;
template<class T>
  requires(sizeof(T) > 1)
int v<T *> = 42;
template<class T> int v<T *> = 1;
int main() { return v<int *>; }
