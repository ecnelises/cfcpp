/* cf-test
purpose = "Resolve a placeholder deduced from an independent expression."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  auto u = Box{};
  decltype(u)::type n = 42;
  return n;
}
int main() { return f<Box>(Box{}); }
