/* cf-test
purpose = "A namespace using-declaration cannot move the primary into the nominated namespace."
clauses = ["temp.friend", "basic.lookup.qual"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
template<class T> int f(T x) { return x.n; }
} // namespace L
namespace N {
using L::f;
}
namespace B {
class X {
  template<class U> friend int N::f(U); // cf-fail
  int n = 42;
};
} // namespace B
int main() { return L::f(B::X{}); }
