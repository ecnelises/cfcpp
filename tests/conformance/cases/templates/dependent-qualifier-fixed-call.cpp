/* cf-test
purpose = "Resolve an independent function result without typename."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
Box value() { return {}; }
template<class T> int f(T t) {
  decltype(value())::type n = 42;
  return n;
}
int main() { return f<Box>(Box{}); }
