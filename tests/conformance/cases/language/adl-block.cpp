/* cf-test
purpose = "A function declaration at block scope suppresses argument-dependent lookup and binds its later namespace definition."
clauses = ["basic.lookup.argdep","basic.scope.block","basic.link"]
mode = "run"
result = 42
*/
namespace data { struct A { int n; }; int read(A x) {return x.n;} }
int main(){int read(data::A); return read(data::A{1}); }
int read(data::A) { return 42; }
