/* cf-test
purpose = "Lookup through a namespace must yield a type concept."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "diagnose"
code = "E.constraint.concept"
*/
namespace NS {
template<class T> constexpr bool C = true;
}
static_assert(requires(int a) {
  { a } -> NS::C; // cf-fail
});
int main() { return 42; }
