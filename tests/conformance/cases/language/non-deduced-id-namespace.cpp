/* cf-test
purpose = "Handle a namespace-qualified primary template."
clauses = ["temp.deduct.call", "temp.deduct.type"]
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
namespace ns {
template<class T> struct Wrap {};
} // namespace ns
template<class T> int f(T, ns::Wrap<typename T::Item> *q) { return 42; }
int main() { return f(Host{}, nullptr); }
