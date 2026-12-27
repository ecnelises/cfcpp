/* cf-test
purpose = "Leave a pragma operator intact during argument prescan when the enclosing expansion stringizes it."
clauses = ["cpp.pragma.op", "cpp.rescan", "cpp.stringize"]
mode = "run"
result = 42
*/
#define STRINGIZE(x) #x
#define FORWARD(x) STRINGIZE(x)
constexpr auto text = FORWARD(_Pragma("vendor test"));
int main() { return text[0] == '_' ? 42 : 1; }
