/* cf-test
purpose = "A redeclaration through an alias preserves reference collapsing."
clauses = ["temp.alias", "dcl.ref"]
mode = "run"
result = 42
*/
template<class T> using Forward = T &&;
template<class T> using Lvalue = Forward<T &>;
template<class U> using Lvalue = U &;
int main() {
  int i = 21;
  Lvalue<int> v = i;
  v *= 2;
  return i;
}
