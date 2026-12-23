/* cf-test
purpose = "Preserve the defining namespace through a chain of aliases."
clauses = ["temp.deduct.call", "temp.deduct.type", "temp.alias"]
mode = "run"
result = 42
*/
namespace north {
template <class T> struct Box {};
template <class T> using Outer = Box<T>;
} // namespace north
namespace south {
template <class T> struct Box {};
} // namespace south
struct Mix : north::Box<int>, south::Box<char> {};

namespace south {
template <class T> using Alias = north::Outer<T>;
template <class T> int pick(const Alias<T> &) { return 38 + sizeof(T); }
} // namespace south
int main() { return south::pick(Mix{}); }
