/* cf-test
purpose = "Retain a constrained member head through a namespace qualifier."
clauses = ["temp.mem", "temp.constr.decl"]
mode = "run"
result = 42
*/
namespace NS {
template<class X> struct A {
  template<class U> static constexpr int v = 0;
};
} // namespace NS
template<class X>
template<class T>
  requires(sizeof(T) == 4)
constexpr int NS::A<X>::v<T> = 42;
int main() { return NS::A<int>::v<char> + NS::A<int>::v<int>; }
