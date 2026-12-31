/* cf-test
purpose = "Declare a typedef with a dependent decltype qualifier."
clauses = ["dcl.type.decltype"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  typedef typename decltype(t)::type V;
  V n = 42;
  return n;
}
int main() { return f(Box{}); }
