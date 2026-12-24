/* cf-test
purpose = "Reject a resource query outside a preprocessing condition."
clauses = ["cpp.cond"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
int n = __has_embed("embed.txt"); // cf-fail
