/* cf-test
purpose = "A typename can name a nested type through a dependent decltype qualifier"
clauses = ["dcl.type.decltype","temp.param"]
mode = "run"
result = 42
*/
template <class T> struct Fixed {
  using type = T;
  T data;
  constexpr Fixed(T v) noexcept : data(v) {}
};
template <class F> constexpr int read(F f) {
  using T = typename decltype(f)::type;
  T v = 42;
  return v;
}
int main() { return read(Fixed{7}); }
