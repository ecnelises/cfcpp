/* cf-test
purpose = "A void expression can satisfy a compound requirement with an empty argument list."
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
template<class T, class U = void>
concept Match = Same<T, U>::value;
void done();
static_assert(requires {
  { done() } -> Match<>;
});
int main() { return 42; }
