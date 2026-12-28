/* cf-test
purpose = "Insert the implicit argument independently into successive compound requirements."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "run"
result = 42
*/
template<class T, class... Us>
concept Just = sizeof...(Us) == 0 && sizeof(T) == 4;
static_assert(requires(int a) {
  { a } -> Just<>;
  { a + 1 } -> Just<>;
});
int main() { return 42; }
