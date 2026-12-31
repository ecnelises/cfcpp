/* cf-test
purpose = "Follow a local variable with a dependent declared type."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  T u = t;
  typename decltype(u)::type n = 42;
  return n;
}
int main() { return f<Box>(Box{}); }
