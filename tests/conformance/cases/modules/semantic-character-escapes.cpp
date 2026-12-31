/* cf-test
purpose = "Apply the target character rules to numeric escapes, a quote and a backslash after import."
clauses = ["module.import", "lex.ccon", "temp.inst"]
units = ["units/semantic_character_escapes.cppm"]
mode = "run"
result = 42
*/
import semantic_character_escapes;
static_assert(high(0) == '\xff');
static_assert(diff(42) == 42 && mix(42) == 42);
int main() { return mix(diff(42)); }
