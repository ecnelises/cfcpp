/* cf-test
purpose = "A fixed argument and a trailing pack share their positions with ordinary class template binding."
clauses = ["temp.alias", "temp.variadic"]
mode = "run"
result = 42
*/
template<class T, class... Ts> struct Pack {
  T head;
  static constexpr int n = sizeof...(Ts);
};
template<class A, class B> using Data = Pack<A, B, const A, B *>;
int main() {
  Data<int, long> a{39};
  Pack<int, long, const int, long *> &b = a;
  return b.head + b.n;
}
