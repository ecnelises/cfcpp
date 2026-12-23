/* cf-test
purpose = "Use the same nested namespace lookup for a type and an expression."
clauses = ["namespace.udir", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace api::detail {
struct Data {
  int n;
};
constexpr int read(Data d) { return d.n; }
} // namespace api::detail
using namespace api;
detail::Data data{42};
int main() {
  detail::Data copy = data;
  return detail::read(copy);
}
