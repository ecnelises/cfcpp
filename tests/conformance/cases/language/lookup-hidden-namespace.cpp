/* cf-test
purpose = "Select the inner namespace function before an outer class template."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
template <class> struct Tag {};
namespace N {
int Tag(int value) { return value; }
int f(int v) { return Tag(v); }
} // namespace N
int main() { return N::f(42); }
