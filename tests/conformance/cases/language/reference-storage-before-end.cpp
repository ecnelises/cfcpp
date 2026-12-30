/* cf-test
purpose = "Bind one element before a valid past-the-end pointer."
clauses = ["dcl.ref"]
mode = "run"
result = 42
*/
constexpr int x[] = {1, 42};
constexpr const int *end = x + 2;
constexpr const auto &r = *(end - 1);
static_assert(&r + 1 == end);
int main() { return r; }
