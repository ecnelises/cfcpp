/* cf-test
purpose = "Resolve a namespace-qualified owner with renamed template parameters."
clauses = ["temp.mem.func","basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace app {
template <class T> struct X {
  T x;
  T get() const;
};
} // namespace app
template <class U> U app::X<U>::get() const { return x; }
int main() { return app::X<int>{42}.get(); }
