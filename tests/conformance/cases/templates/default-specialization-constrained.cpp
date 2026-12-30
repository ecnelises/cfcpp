/* cf-test
purpose = "Apply the associated constraint before constructing the variable."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
};
template<class T>
concept Has = requires(T t) { t.n; };
template<Has T> constexpr T x;
int main() { return x<X>.n; }
