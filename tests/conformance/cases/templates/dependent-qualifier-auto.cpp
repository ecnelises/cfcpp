/* cf-test
purpose = "Track a deduced local initialized from a dependent parameter."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  auto u = t;
  typename decltype(u)::type n = 42;
  return n;
}
int main() { return f<Box>(Box{}); }
