/* cf-test
purpose = "Use the pointee as the type of the partial specialization."
clauses = ["temp.decls"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
};
template<class T> constexpr int x = 0;
template<class T> constexpr T x<T *>;
int main() { return x<X *>.n; }
