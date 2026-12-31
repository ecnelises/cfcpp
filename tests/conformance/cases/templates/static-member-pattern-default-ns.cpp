/* cf-test
purpose = "Bind an enclosing qualified template and a dependent default."
clauses = ["temp.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class X> struct A {
  template<class U, class V = U> static constexpr int v = 0;
};
} // namespace NS
template<class X> template<class T> constexpr int NS::A<X>::v<T, T> = 42;
int main() { return NS::A<int>::v<char> + NS::A<int>::v<int, char>; }
