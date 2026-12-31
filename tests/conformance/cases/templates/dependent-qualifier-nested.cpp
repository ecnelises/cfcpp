/* cf-test
purpose = "Follow the type of a dependent member access."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
struct W {
  Box mem;
  Box get() { return mem; }
};
template<class T> int f(T t) {
  typename decltype(t.mem)::type n = 42;
  return n;
}
int main() { return f<W>(W{}); }
