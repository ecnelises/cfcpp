/* cf-test
purpose = "Compare a qualified template-id whose namespace does not depend on any argument."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
namespace ns {
template <class T> struct Box {};
} // namespace ns
template <class T> int pick(const ns::Box<T> &, const ns::Box<T> &) {
  return 42;
}
template <class T, class U> int pick(const ns::Box<T> &, const ns::Box<U> &) {
  return 1;
}
int main() {
  ns::Box<int> v;
  return pick(v, v);
}
