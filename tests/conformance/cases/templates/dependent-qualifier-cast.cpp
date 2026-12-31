/* cf-test
purpose = "Qualify the result of a cast to a dependent type."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  typename decltype(static_cast<T>(t))::type n = 42;
  return n;
}
int main() { return f<Box>(Box{}); }
