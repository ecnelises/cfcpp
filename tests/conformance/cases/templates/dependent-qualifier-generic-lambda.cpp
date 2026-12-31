/* cf-test
purpose = "Qualify a type with a generic lambda parameter."
clauses = ["dcl.type.decltype"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  return [](auto p) {
    typename decltype(p)::type n = 42;
    return n;
  }(t);
}
int main() { return f(Box{}); }
