/* cf-test
purpose = "A top-level qualifier on a pointer alias qualifies the pointer in an equivalent redeclaration."
clauses = ["temp.alias", "dcl.ptr"]
mode = "run"
result = 42
*/
template<class T> using Pointer = T *;
template<class T> using Alias = const Pointer<T>;
template<class U> using Alias = U *const;
int main() {
  int i = 42;
  Alias<int> p = &i;
  return *p;
}
