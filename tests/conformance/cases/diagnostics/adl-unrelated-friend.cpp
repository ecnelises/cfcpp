/* cf-test
purpose = "A friend of an unrelated class in the associated namespace is not a candidate."
clauses = ["basic.lookup.argdep","class.friend"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace data {
struct N {};
struct Other { friend int read(N n){ return 42; } };
}
int main() { return read(data::N{}); } // cf-fail
