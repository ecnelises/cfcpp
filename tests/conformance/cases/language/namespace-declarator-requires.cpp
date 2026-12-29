/* cf-test
purpose = "Resolve an unqualified name in a trailing requires-clause."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace N {
constexpr bool yes = true;
template<class T>
int f(T)
  requires yes;
} // namespace N
template<class T>
int N::f(T x)
  requires yes
{
  return x;
}
int main() { return N::f(42); }
