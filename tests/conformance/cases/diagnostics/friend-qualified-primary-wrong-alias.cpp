/* cf-test
purpose = "Resolve aliases in the two lexical contexts before comparing their types."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
using I = int;
template<class T> I f(T x) { return x.n; }
} // namespace L
namespace B {
using I = long;
class X {
  template<class T> friend I L::f(T); // cf-fail
};
} // namespace B
int main() { return 42; }
