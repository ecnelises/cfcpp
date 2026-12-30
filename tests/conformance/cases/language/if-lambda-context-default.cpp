/* cf-test
purpose = "Discard a branch while instantiating the default argument of a function template."
clauses = ["stmt.if", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct Big {
  int data;
};
template<class T>
int f(int i = [] {
  if constexpr (sizeof(T) == 1)
    return T::absent;
  else
    return 42;
}()) {
  return i;
}
int main() { return f<Big>(); }
