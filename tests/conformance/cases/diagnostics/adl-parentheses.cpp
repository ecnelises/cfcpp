/* cf-test
purpose = "A parenthesized function name requires a declaration from ordinary lookup."
clauses = ["basic.lookup.argdep"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace data { struct A {}; int read(A) { return 42; } }
int main(){ return (read)(data::A{}); } // cf-fail
