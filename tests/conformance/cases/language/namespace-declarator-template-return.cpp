/* cf-test
purpose = "Resolve an alias in the trailing result of a function template."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace N {
using R = int;
template<class T> R f(T);
} // namespace N
template<class T> auto N::f(T t) -> R { return t; }
int main() { return N::f(42); }
