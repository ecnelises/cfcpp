/* cf-test
purpose = "The implicit type of an lvalue expression retains its reference."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "run"
result = 42
*/
template<class, class> struct Same {
  static constexpr bool value = false;
};
template<class T> struct Same<T, T> {
  static constexpr bool value = true;
};
template<class T, class U = int &>
concept Just = Same<T, U>::value;
static_assert(requires(int a) {
  { a } -> Just<>;
});
int main() { return 42; }
