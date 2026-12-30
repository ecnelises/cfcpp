/* cf-test
purpose = "Ignore a function outside the unscoped enumeration's namespace."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
int red() { return 1; }
namespace L {
enum V { red = 42 };
}
template<class T> constexpr auto get() { return T::red; }
int main() { return int(get<L::V>()); }
