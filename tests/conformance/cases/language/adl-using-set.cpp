/* cf-test
purpose = "Overload resolution includes functions from both block-scope using-declarations."
clauses = ["basic.lookup.argdep","namespace.udecl"]
mode = "run"
result = 42
*/
namespace first { int add(int n) { return n*3; } }
namespace second { long add(long n) { return n*4; } }
int main() { using first::add; using second::add; return add(10) + add(3L); }
