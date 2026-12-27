/* cf-test
purpose = "A pragma in a stringized argument remains an unevaluated sequence of preprocessing tokens."
clauses = ["cpp.pragma.op", "cpp.stringize"]
mode = "run"
result = 42
*/
#define TEXT(x) #x
constexpr char text[] = TEXT(_Pragma(42));
static_assert(sizeof(text) == sizeof("_Pragma(42)"));
int main() { return text[0] == '_' ? 42 : 1; }
