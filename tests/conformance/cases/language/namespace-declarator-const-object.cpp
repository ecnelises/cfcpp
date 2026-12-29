/* cf-test
purpose = "Match a prior extern const variable and resolve its initializer."
clauses = ["dcl.meaning"]
mode = "run"
result = 42
*/
namespace N {
extern const int x;
constexpr int init = 42;
} // namespace N
const int N::x = init;
int main() { return N::x; }
