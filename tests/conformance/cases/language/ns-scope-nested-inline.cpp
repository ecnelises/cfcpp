/* cf-test
purpose = "An inline namespace can introduce a nested namespace used as a qualifier."
clauses = ["namespace.udir", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace api {
inline namespace v1 {
namespace detail {
inline constexpr int value = 42;
}
} // namespace v1
} // namespace api
int main() { return api::detail::value; }
