/* cf-test
purpose = "A block-scope declaration alone does not make the function visible after the block."
clauses = ["basic.lookup.argdep","basic.scope.block"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace data { struct A {}; }
int f(){int read(data::A); return 0;}
int main() { return read(data::A{}); } // cf-fail
