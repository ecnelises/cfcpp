/* cf-test
purpose = "Search bases using the qualified name of the primary template."
clauses = ["temp.deduct.call", "temp.deduct.type", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace a {
template <class T> struct Box {};
} // namespace a
namespace b {
template <class T> struct Box {};
} // namespace b
struct Mix : a::Box<int>, b::Box<char> {};
template <class T> int pick(const a::Box<T> &) { return 38 + sizeof(T); }
int main() { return pick(Mix{}); }
