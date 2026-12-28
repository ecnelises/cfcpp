/* cf-test
purpose = "Distinguish the attachment of an alias template from that of an ordinary type alias."
clauses = ["module.unit", "basic.link"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
export module m;
extern "C++" {
template<class T> using Alias = T;
}
template<class T> using Alias = T; // cf-fail
