/* cf-test
purpose = "Reject undefining the empty resource result."
clauses = ["cpp.predefined"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#undef __STDC_EMBED_EMPTY__ // cf-fail
