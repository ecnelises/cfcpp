/* cf-test
purpose = "Resolve an alias whose target is an alias"
clauses = ["namespace.alias"]
mode = "run"
result = 42
*/
namespace n {
int x = 42;
}
namespace x = n;
namespace y = x;
int main() { return y::x; }
