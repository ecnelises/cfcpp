/* cf-test
purpose = "Use a dependent C-style cast in the operand of decltype."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  typename decltype((T)t)::type n = 42;
  return n;
}
int main() { return f<Box>(Box{}); }
