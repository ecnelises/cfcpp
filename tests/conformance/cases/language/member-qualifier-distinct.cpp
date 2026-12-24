/* cf-test
purpose = "Resolve two injected class names as one template before selecting the base."
clauses = ["expr.ref", "basic.lookup.qual", "temp.local"]
mode = "run"
result = 42
*/
namespace n {
template <int K> struct Value {
  int v;
  int get() { return v + K; }
};
} // namespace n
struct Combined : n::Value<1>, n::Value<3> {};
int main() {
  Combined obj;
  obj.Value<1>::v = 17;
  obj.Value<3>::v = 21;
  return obj.Value<1>::get() + obj.Value<3>::get();
}
