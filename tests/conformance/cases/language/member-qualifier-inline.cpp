/* cf-test
purpose = "Resolve a namespace alias and inline namespace on the path to a base."
clauses = ["expr.ref", "basic.lookup.qual", "namespace.alias"]
mode = "run"
result = 42
*/
namespace outer {
inline namespace v1 {
template <class T> struct Read {
  T value;
  T get() { return value; }
};
} // namespace v1
} // namespace outer
namespace api = outer;
struct X : api::Read<int> {};
int main() {
  X x;
  auto p = &x;
  p->api::Read<int>::value = 42;
  return p->api::Read<int>::get();
}
