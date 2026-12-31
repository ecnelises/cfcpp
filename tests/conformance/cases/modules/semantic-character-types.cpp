/* cf-test
purpose = "Keep the distinct types of character literals for deduction and overload resolution in an importer."
clauses = ["module.import", "lex.ccon", "temp.inst", "over.match"]
units = ["units/semantic_character_types.cppm"]
mode = "run"
result = 42
*/
import semantic_character_types;
constexpr int tag(char) { return 1; }
constexpr int tag(wchar_t) { return 2; }
constexpr int tag(char8_t) { return 4; }
constexpr int tag(char16_t) { return 8; }
constexpr int tag(char32_t) { return 16; }
constexpr int tag(int) = delete;
static_assert(narrow(0) == 'A' && wide(0) == L'\u03a9');
static_assert(byte(0) == 255 && word(0) == 0x3a9 && point(0) == 0x1f600);
int main() {
  return 11 + tag(narrow(0)) + tag(wide(0)) + tag(byte(0))
            + tag(word(0)) + tag(point(0));
}
