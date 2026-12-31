/* cf-test
purpose = "Follow a call with a dependent argument."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class U> U pick(U t) { return t; }
template<class T> int f(T t) {
  typename decltype(pick(t))::type n = 42;
  return n;
}
int main() { return f<Box>(Box{}); }
