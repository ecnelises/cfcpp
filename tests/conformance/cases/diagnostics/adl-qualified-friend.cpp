/* cf-test
purpose = "A friend first declared in a class is invisible to qualified lookup."
clauses = ["basic.lookup.argdep","class.friend","basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace data { struct N { friend int read(N) { return 42; } }; }
int main() { return data::read(data::N{}); } // cf-fail
