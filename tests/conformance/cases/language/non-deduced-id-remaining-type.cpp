/* cf-test
purpose = "A separate type parameter inside the same template-id is still deduced."
clauses = ["temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
struct Host {
  using Item = int;
  static constexpr int value = 2;
};
template<class T, int N = 2> struct Box {
  int n = 42;
};
using B = Box<int>;
template<class T, class U> int f(T, Box<U, T::value> *p) { return p->n; }
int main() {
  B b;
  return f(Host{}, &b);
}
