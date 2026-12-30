/* cf-test
purpose = "Use an explicitly initialized specialization for an integer."
clauses = ["temp.decls"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
};
template<class T> constexpr T x;
template<> constexpr int x<int> = 42;
int main() { return x<int>; }
