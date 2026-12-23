/* cf-test
purpose = "Look up a primary template in the scope of the declaring function."
clauses = ["temp.deduct.call", "temp.deduct.type", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace a {
template <class T> struct Box {};
template <class T> int pick(const Box<T> &) { return 38 + sizeof(T); }
} // namespace a
namespace b {
template <class T> struct Box {};
} // namespace b
struct Mix : a::Box<int>, b::Box<char> {};
int main() { return a::pick(Mix{}); }
