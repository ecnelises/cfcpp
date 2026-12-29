/* cf-test
purpose = "Use a namespace constant as an array bound."
clauses = ["basic.scope.namespace", "dcl.array"]
mode = "run"
result = 42
*/
namespace N {
constexpr int size = 2;
extern int nums[2];
} // namespace N
int N::nums[size] = {40, 2};
int main() { return N::nums[0] + N::nums[1]; }
