/* cf-test
purpose = "Resolve a fixed temporary without typename."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  decltype(Box{})::type n = 42;
  return n;
}
int main() { return f<Box>(Box{}); }
