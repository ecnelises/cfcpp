/* cf-test
purpose = "Match a trailing return type."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
namespace L {
template<class T> auto f(T x) -> int { return x.n; }
} // namespace L
class X {
  template<class T> friend auto L::f(T) -> int;
  int n = 42;
};
int main() { return L::f(X{}); }
