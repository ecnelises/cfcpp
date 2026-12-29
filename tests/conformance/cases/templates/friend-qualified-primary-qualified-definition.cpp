/* cf-test
purpose = "Keep the grant when the out-of-namespace definition arrives."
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
template<class T> int L::f(T x) { return x.i; }
int main() { return L::f(X{}); }
