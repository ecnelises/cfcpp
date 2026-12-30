/* cf-test
purpose = "Copy the specialization into another constexpr variable."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
};
template<class T> constexpr T x;
template<class T> constexpr T x2 = x<T>;
int main() { return x2<X>.n; }
