/* cf-test
purpose = "Resolve a qualified class declared in a later namespace."
clauses = ["temp.dep", "basic.lookup.qual"]
mode = "run"
result = 42
*/
template<class T>
concept field = requires { T::x; };
namespace N {
struct A {
  int x;
};
} // namespace N
int main() { return field<N::A> ? 42 : 0; }
