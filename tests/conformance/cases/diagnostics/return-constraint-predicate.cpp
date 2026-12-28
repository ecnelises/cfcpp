/* cf-test
purpose = "A variable template cannot supply the return type constraint even inside a dependent concept."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "diagnose"
code = "E.constraint.concept"
*/
template<class> constexpr bool C = true;
template<class U>
concept Has = requires(U x) {
  { x } -> C; // cf-fail
};
static_assert(Has<int>);
int main() { return 42; }
