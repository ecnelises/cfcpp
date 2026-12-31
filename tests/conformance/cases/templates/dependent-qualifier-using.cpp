/* cf-test
purpose = "Allow an implicit type in the defining type of a local alias."
clauses = ["temp.dep.type", "temp.res"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  using I = decltype(t)::type;
  I n = 42;
  return n;
}
int main() { return f<Box>(Box{}); }
