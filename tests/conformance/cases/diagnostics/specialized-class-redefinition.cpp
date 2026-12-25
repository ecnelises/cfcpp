/* cf-test
purpose = "Two equivalent type spellings cannot introduce distinct definitions."
clauses = ["temp.expl.spec", "basic.def.odr"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct Value;
template<> struct Value<int> { int n; };
template<> struct Value<signed int> { int n; }; // cf-fail
