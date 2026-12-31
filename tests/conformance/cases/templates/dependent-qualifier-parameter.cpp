/* cf-test
purpose = "Use an explicitly qualified type of a dependent parameter."
clauses = ["temp.dep.type", "dcl.type.decltype"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  typename decltype(t)::type n = 42;
  return n;
}
int main() { return f<Box>(Box{}); }
