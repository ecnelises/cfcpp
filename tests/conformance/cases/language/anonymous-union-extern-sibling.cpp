/* cf-test
purpose = "A namespace-scope union member coexists with an extern declaration in a sibling namespace."
clauses = ["class.union.anon", "basic.link"]
mode = "run"
result = 42
*/
namespace first { extern int x; }
namespace second { static union { int x; }; }
namespace first { int x = 20; extern int x; }
int main() { second::x = 22; return first::x + second::x; }
