/* cf-test
purpose = "An unqualified friend template-id requires a visible template."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
template<class T> int f(T);
}
namespace B {
class X {
  friend int f<int>(int); // cf-fail
  static constexpr int x = 42;
};
} // namespace B
namespace L {
template<class T> int f(T) { return B::X::x; }
} // namespace L
int main() { return L::f(1); }
