/* cf-test
purpose = "Use a globally attached class template specialization as a function parameter."
clauses = ["module.unit", "dcl.link", "basic.link"]
units = ["units/global_link_templ.cppm"]
mode = "run"
result = 42
*/
namespace wire {
template<class T> struct Box {
  T x;
};
int value(Box<int>);
} // namespace wire
int main() { return wire::value({42}); }
