/* cf-test
purpose = "Resolve a concept name through a namespace alias."
clauses = ["temp.arg.template", "basic.lookup.qual"]
mode = "run"
result = 42
years = [26]
*/
namespace data {
template <class>
concept OK = true;
}
namespace d = data;
template <template <class> concept C> int f() { return C<int> ? 42 : 1; }
int main() { return f<d::OK>(); }
