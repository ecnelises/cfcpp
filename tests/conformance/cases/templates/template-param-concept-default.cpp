/* cf-test
purpose = "Apply a default concept template argument."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class>
concept Yes = true;
template <template <class> concept C = Yes> constexpr bool result = C<int>;
static_assert(result<>);
int main() { return 42; }
