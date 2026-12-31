/* cf-test
purpose = "Distinguish a local with fixed type from its dependent initializer."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  Box u = t;
  decltype(u)::type n = 42;
  return n;
}
int main() { return f<Box>(Box{}); }
