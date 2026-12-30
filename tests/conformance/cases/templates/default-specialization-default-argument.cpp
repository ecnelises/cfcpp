/* cf-test
purpose = "Substitute the member value into a non-type default template argument."
clauses = ["expr.const", "temp.param"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
};
template<class T> constexpr T x;
template<class T, int V = x<T>.n> int f() { return V; }
int main() { return f<X>(); }
