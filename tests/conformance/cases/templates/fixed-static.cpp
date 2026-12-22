/* cf-test
purpose = "A decltype qualifier allows access to a static data member"
clauses = ["dcl.type.decltype","temp.param"]
mode = "run"
result = 42
*/
template <class T> struct Fixed {
  using type = T;
  T data;
  constexpr Fixed(T v) noexcept : data(v) {}
};
template <class F> int read(F f) { return decltype(f)::value; }
struct X {
  static constexpr int value = 42;
};
int main() { return read(X{}); }
