/* cf-test
purpose = "Start the base alias search in the global namespace."
clauses = ["class.member.lookup"]
mode = "run"
result = 42
*/
struct B {
  static int get(int i) { return i; }
};
namespace N {
using C = B;
}
template<class T> struct A : ::N::C {
  int f() { return get(42); }
};
int main() { return A<int>{}.f(); }
