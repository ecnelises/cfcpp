/* cf-test
purpose = "An inherited field in a template hides a type introduced by a namespace directive."
clauses = ["class.member.lookup", "basic.lookup.unqual", "namespace.udir"]
mode = "run"
result = 42
*/
namespace N {
using days = int;
}
struct B {
  int days = 42;
};
template <class T> struct A : B {
  int read() { return days; }
};
using namespace N;
int main() {
  A<int> a;
  return a.read();
}
