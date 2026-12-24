/* cf-test
purpose = "Keep nested template arguments distinct from the final member and its overloads."
clauses = ["expr.ref", "basic.lookup.qual", "temp.names"]
mode = "run"
result = 42
*/
namespace a {
template <class> struct Box {};
} // namespace a
namespace b {
template <class T> struct Reader {
  int read(T) { return 42; }
  int read(int) { return 1; }
};
} // namespace b
struct D : b::Reader<a::Box<long>> {};
int main() {
  D d;
  return d.b::Reader<a::Box<long>>::read(a::Box<long>());
}
