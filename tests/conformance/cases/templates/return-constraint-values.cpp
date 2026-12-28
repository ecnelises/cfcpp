/* cf-test
purpose = "An empty expansion of explicit constant arguments leaves only the result type."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "run"
result = 42
*/
template<class T, int... Ns>
concept Just = sizeof...(Ns) == 0;
template<int... Vs>
concept Pass = requires(int a) {
  { a } -> Just<Vs...>;
};
static_assert(Pass<>);
static_assert(!Pass<3>);
int main() { return 42; }
