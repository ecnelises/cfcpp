/* cf-test
purpose = "Reject a contradictory noexcept condition."
clauses = ["temp.friend", "except.spec"]
mode = "diagnose"
code = "E.except.spec"
*/
namespace L {
template<class T> int f(T) noexcept;
}
struct X {
  template<class V> friend int L::f(V) noexcept(false); // cf-fail
};
int main() { return 42; }
