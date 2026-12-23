/* cf-test
purpose = "An explicitly qualified concept stays visible behind a namespace alias declaration."
clauses = ["temp.concept", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
template <class T>
concept Key = sizeof(T) == 4;
namespace map {
using Key = int;
template <::Key T> constexpr Key pick(T x) { return x; }
} // namespace map
int main() { return map::pick(42); }
