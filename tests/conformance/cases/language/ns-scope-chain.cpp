/* cf-test
purpose = "Resolve a nested alias followed by an extended namespace member"
clauses = ["namespace.def","namespace.alias"]
mode = "run"
result = 42
*/
namespace s {
namespace r {}
namespace v = s::r;
namespace r::x {
int n = 42;
}
} // namespace s
namespace v = s::v;
int main() { return v::x::n; }
