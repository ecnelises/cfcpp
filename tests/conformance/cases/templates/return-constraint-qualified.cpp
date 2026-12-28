/* cf-test
purpose = "Use a namespace alias to name a concept followed by an empty argument list."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "run"
result = 42
*/
namespace ns {
template<class T>
concept C = sizeof(T) == 4;
}
namespace nick = ns;
static_assert(requires(int x) {
  { x } -> nick::C<>;
});
int main() { return 42; }
