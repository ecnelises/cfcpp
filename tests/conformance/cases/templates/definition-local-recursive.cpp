/* cf-test
purpose = "Permit recursive use of a function template with a local argument."
clauses = ["temp.dep.expr"]
mode = "run"
result = 42
*/
template<class T> int f(T t) {
  int n = 42;
  if constexpr (sizeof(T) == 1)
    return f(n);
  return n;
}
int main() { return f(char{}); }
