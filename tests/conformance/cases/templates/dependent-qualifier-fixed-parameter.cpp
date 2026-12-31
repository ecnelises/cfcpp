/* cf-test
purpose = "Resolve a parameter with a fixed type inside a template."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(Box t) {
  decltype(t)::type n = 42;
  return n;
}
int main() { return f<Box>(Box{}); }
