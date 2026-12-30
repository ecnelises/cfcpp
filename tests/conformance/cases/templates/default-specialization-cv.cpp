/* cf-test
purpose = "Preserve an explicit const qualifier."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
};
template<class T> inline constexpr const T x;
int main() { return x<X>.n; }
