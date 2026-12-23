/* cf-test
purpose = "Follow a namespace alias when matching a base specialization."
clauses = ["temp.deduct.call", "temp.deduct.type", "namespace.alias"]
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

namespace facade {
namespace source = north;
}
template <class T> int pick(const facade::source::Box<T> &) {
  return 38 + sizeof(T);
}
int main() { return pick(Mix{}); }
