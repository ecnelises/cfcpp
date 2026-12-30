/* cf-test
purpose = "A separate parameter is still deduced after leaving the pointer unbound."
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
template<class T, class U> int f(T, Box<typename T::Item> *, U) {
  return 40 + sizeof(U);
}
int main() { return f(Host{}, nullptr, short(2)); }
