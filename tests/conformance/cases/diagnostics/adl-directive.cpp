/* cf-test
purpose = "A using-directive in an associated namespace does not add its target to argument-dependent lookup."
clauses = ["basic.lookup.argdep"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace data { struct A {}; }
namespace other { int read(data::A) { return 42; } }
namespace data { using namespace other; }
int main(){ return read(data::A{}); } // cf-fail
