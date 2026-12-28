/* cf-test
purpose = "A compound requirement can name a concept introduced by a using-declaration."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "run"
result = 42
*/
namespace ns {
template<class T>
concept C = sizeof(T) == 4;
}
using ns::C;
static_assert(requires(int x) {
  { x } -> C<>;
});
int main() { return 42; }
