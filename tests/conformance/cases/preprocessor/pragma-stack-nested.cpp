/* cf-test
purpose = "Save undefined and defined macro states independently, including nested saves of the same spelling."
clauses = ["cpp.pragma.op", "cpp.pragma", "cpp.scope"]
mode = "run"
result = 42
*/
#pragma push_macro("LEFT")
#define LEFT 2
#pragma push_macro("LEFT")
#undef LEFT
#define LEFT 1
#define RIGHT 40
#pragma push_macro("RIGHT")
#undef RIGHT
#define RIGHT 3
_Pragma("pop_macro(\"LEFT\")")
constexpr int delta = LEFT;
#pragma pop_macro("LEFT")
#ifdef LEFT
#error unexpected definition
#endif
#pragma pop_macro("RIGHT")
int main() { return RIGHT + delta; }
