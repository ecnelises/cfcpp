/* cf-test
purpose = "Round-trip constexpr string-literal pointers (including inline constexpr variables, nonzero offsets, aggregates, arrays, and char16_t strings) through semantic module interfaces."
clauses = ["module.interface", "expr.const", "lex.string"]
mode = "run"
result = 42
units = ["units/semantic_string_const.cppm"]
*/
import semantic_string_const;

static_assert(greeting[0] == 'h' && greeting[4] == 'o' && greeting[5] == '\0');
static_assert(tail[0] == 'c' && tail[3] == 'f');
static_assert(inline_tag[0] == 'c' && inline_tag[4] == 'p');
static_assert(item.text[0] == 'o' && item.code == 30);
static_assert(names[0][1] == 'b' && names[1][2] == 'e');
static_assert(wide[0] == u'h' && wide[1] == u'i' && wide[2] == u'\0');

int main() {
  if (greeting[5] != '\0' || inline_tag[0] != 'c' || wide[1] != u'i')
    return 1;
  return item.code + (greeting[4] - greeting[0]) + (tail[3] - tail[0]) +
         (names[1][2] - names[0][1]) - 1;
}
