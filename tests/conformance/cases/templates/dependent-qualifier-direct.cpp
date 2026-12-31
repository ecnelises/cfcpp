/* cf-test
purpose = "Direct-initialize an object of a nested type."
clauses = ["dcl.type.decltype"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  typename decltype(t)::type n(42);
  return n;
}
int main() { return f(Box{}); }
