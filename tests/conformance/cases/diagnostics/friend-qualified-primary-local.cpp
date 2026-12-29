/* cf-test
purpose = "A local class cannot introduce a friend template."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
template<class T> int f(T v) { return v.n; }
} // namespace L
int main() {
  class X {
    template<class U> friend int L::f(U); // cf-fail
  };
  return 42;
}
