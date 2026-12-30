/* cf-test
purpose = "Bind a matching pointer without conversion."
clauses = ["temp.deduct.call", "conv.ptr"]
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
template<class T> int f(T, Box<typename T::Item> *p) { return p->n; }
int main() {
  B b;
  return f(Host{}, &b);
}
