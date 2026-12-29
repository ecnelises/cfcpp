/* cf-test
purpose = "A qualified static data assignment is unaffected."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class T> struct B {
  static inline int n = 1;
};
int main() {
  B<int>::n = 42;
  return B<int>::n;
}
