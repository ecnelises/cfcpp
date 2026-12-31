/* cf-test
purpose = "Search a base in the namespace of an out-of-class definition."
clauses = ["class.member.lookup"]
mode = "run"
result = 42
*/
namespace P {
struct B {
  static int get(int i) { return i; }
};
template<class T> struct A : B {
  int f();
};
} // namespace P
template<class T> int P::A<T>::f() { return get(42); }
int main() { return P::A<int>{}.f(); }
