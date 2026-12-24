/* cf-test
purpose = "Resolve qualified primary templates through namespace aliases."
clauses = ["temp.arg.template", "basic.lookup.qual"]
mode = "run"
result = 42
years = [26]
*/
namespace data {
template <class> constexpr int v = 42;
}
namespace d = data;
template <template <class> auto V> int f() { return V<char>; }
int main() { return f<d::v>(); }
