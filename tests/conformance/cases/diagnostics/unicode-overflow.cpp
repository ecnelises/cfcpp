/* cf-test
purpose = "A numeric escape must fit in one UTF-16 code unit."
clauses = ["lex.charset","lex.string"]
mode = "diagnose"
code = "E.lex.escape"
*/
const auto s = u"\x10000"; // cf-fail
