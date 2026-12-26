/* cf-test
purpose = "Use a C object declared with an unknown bound in a second namespace."
clauses = ["dcl.link", "dcl.array"]
mode = "run"
result = 42
*/
namespace A {
extern "C" int table[];
}
namespace B {
extern "C" int table[2] = {40, 2};
}
int main() { return A::table[0] + B::table[1]; }
