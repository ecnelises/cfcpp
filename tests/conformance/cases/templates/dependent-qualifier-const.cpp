/* cf-test
purpose = "Preserve const on a dependent qualified type."
clauses = ["dcl.type.decltype"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  const typename decltype(t)::type n = 42;
  return n;
}
int main() { return f(Box{}); }
