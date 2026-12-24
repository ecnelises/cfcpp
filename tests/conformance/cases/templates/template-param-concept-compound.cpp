/* cf-test
purpose = "Use a concept template parameter in a compound requirement."
clauses = ["temp.arg.template", "expr.prim.req.compound"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> concept C, class T>
concept Test = requires(T t) {
  { t + t } -> C;
};
static_assert(Test<Four, int>);
static_assert(!Test<Four, double>);
int main() { return 42; }
