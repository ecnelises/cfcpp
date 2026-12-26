/* cf-test
purpose = "Definitions without an explicit language specification inherit C linkage."
clauses = ["dcl.link"]
mode = "run"
result = 42
*/
namespace first {
extern "C" int x;
extern "C" int eval();
}
int first::x = 40;
int first::eval() { return first::x + 2; }
namespace second {
extern "C" int x;
extern "C" int eval();
}
int main() { return second::x == 40 ? second::eval() : 0; }
