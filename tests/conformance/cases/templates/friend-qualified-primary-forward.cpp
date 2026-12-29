/* cf-test
purpose = "Attach friendship to the declaration before the body is available."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T);
}
class X {
  template<class T> friend int L::f(T);
  int i = 42;
};
namespace L {
template<class T> int f(T x) { return x.i; }
} // namespace L
int main() { return L::f(X{}); }
