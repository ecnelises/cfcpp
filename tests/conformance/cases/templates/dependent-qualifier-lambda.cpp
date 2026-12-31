/* cf-test
purpose = "Use a captured parameter to qualify a nested type."
clauses = ["dcl.type.decltype"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  return [t] {
    typename decltype(t)::type n = 42;
    return n;
  }();
}
int main() { return f(Box{}); }
