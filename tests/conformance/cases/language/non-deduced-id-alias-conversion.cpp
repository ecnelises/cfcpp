/* cf-test
purpose = "Carry a dependent nested type through an identity alias before converting."
clauses = ["temp.deduct.call", "temp.alias"]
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
struct Ptr {
  operator Box<int, 2> *() { return nullptr; }
};
template<class T> using Id = T;
template<class T> int f(T, Box<Id<typename T::Item>> const *q) { return 42; }
int main() { return f(Host{}, Ptr{}); }
