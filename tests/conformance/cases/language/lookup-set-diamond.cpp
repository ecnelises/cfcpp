/* cf-test
purpose = "Avoid duplicate candidates along a cycle or nested diamond."
clauses = ["namespace.udir", "namespace.qual"]
mode = "run"
result = 42
*/
namespace x {
int test(int) { return 42; }
} // namespace x
namespace y {
using namespace x;
}
namespace z {
using namespace x;
int test(short) { return 1; }
} // namespace z
namespace u {
using namespace y;
using namespace z;
} // namespace u
namespace y {
using namespace u;
}
int main() { return u::test(0); }
