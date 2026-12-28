/* cf-test
purpose = "Preserve an xvalue reference when prepending the compound requirement argument."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "run"
result = 42
*/
template<class T, class U> struct Same {
  static constexpr bool value = false;
};
template<class T> struct Same<T, T> {
  static constexpr bool value = true;
};
template<class T, class U = int &&>
concept Match = Same<T, U>::value;
int &&get();
static_assert(requires {
  { get() } -> Match<>;
});
int main() { return 42; }
