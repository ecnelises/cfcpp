/* cf-test
purpose = "A matching declaration at namespace scope makes an earlier hidden definition visible to qualified lookup."
clauses = ["basic.lookup.argdep","class.friend","basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace data {
struct N { friend int read(N) { return 42; } };
int read(N);
}
int main() { return data::read(data::N{}); }
