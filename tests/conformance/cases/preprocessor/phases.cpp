/* cf-test
purpose = "A backslash followed immediately by a newline splices lines before tokenization and comment removal."
clauses = ["lex.phases","lex.comment"]
mode = "constexpr"
*/
constexpr int va\
lue = 4/* gap */ + 2;
static_assert(value == 6);
