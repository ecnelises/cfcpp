/* cf-test
purpose = "The extended floating-point suffix is unavailable in C++20."
clauses = ["lex.fcon"]
mode = "diagnose"
code = "E.literal.suffix"
years = [20]
*/
auto value = 1.0f32; // cf-fail
