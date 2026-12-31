/* cf-test
purpose = "Separate integer literal zero from character values during null pointer conversion."
clauses = ["module.import", "lex.ccon", "conv.ptr", "temp.inst"]
units = ["units/semantic_character_zero.cppm"]
mode = "run"
result = 42
*/
import semantic_character_zero;
static_assert(convert<int>() == 0 && nul(0) == 0 && empty<int>() == nullptr);
int main() { return empty<int>() == nullptr ? 42 : 0; }
