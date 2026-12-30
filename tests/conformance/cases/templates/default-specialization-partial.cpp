/* cf-test
purpose = "Select a partial specialization with a fixed class type."
clauses = ["temp.decls"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
};
template<class T> constexpr T x;
template<class T> constexpr X x<T *>;
int main() { return x<char *>.n; }
