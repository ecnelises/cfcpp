/* cf-test
purpose = "Require the friend to repeat a nontrivial associated constraint."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
template<class T>
  requires(sizeof(T) > 1)
int f(T x) {
  return x.n;
}
} // namespace L
namespace B {
class X {
  template<class U> friend int L::f(U); // cf-fail
  int n = 42;
};
} // namespace B
int main() { return 42; }
