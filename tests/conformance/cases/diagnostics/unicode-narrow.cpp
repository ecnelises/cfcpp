/* cf-test
purpose = "A narrow string numeric escape must fit in one byte."
clauses = ["lex.charset","lex.string"]
mode = "diagnose"
code = "E.lex.escape"
*/
const auto s = "\x100"; // cf-fail
