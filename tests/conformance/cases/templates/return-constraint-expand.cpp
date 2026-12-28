/* cf-test
purpose = "Expanding no type arguments must keep the implicit result type as the only argument."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "run"
result = 42
*/
template<class T, class... Us>
concept Just = sizeof...(Us) == 0 && sizeof(T) == 4;
template<class... Ts>
concept Pass = requires(int a) {
  { a } -> Just<Ts...>;
};
static_assert(Pass<>);
static_assert(!Pass<int>);
int main() { return 42; }
