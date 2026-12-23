/* cf-test
purpose = "Compare a qualified primary and the same template through an alias during partial ordering."
clauses = ["temp.deduct.call", "temp.deduct.type", "temp.deduct.partial"]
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

template <class T> int pick(north::Box<T>) { return 0; }
template <class T> int pick(north::Outer<T *>) { return 42; }
int main() { return pick(north::Box<int *>{}); }
