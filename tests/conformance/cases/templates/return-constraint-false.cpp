/* cf-test
purpose = "An unsatisfied return type constraint evaluates to false with an empty argument list."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "run"
result = 42
*/
template<class T, class... Us>
concept Just = sizeof...(Us) == 0 && sizeof(T) == 4;
static_assert(!requires(short a) {
  { a } -> Just<>;
});
int main() { return 42; }
