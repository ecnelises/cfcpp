/* cf-test
purpose = "A redeclared alias that forwards a different value parameter changes its type."
clauses = ["temp.arg.nontype", "temp.param", "temp.alias", "temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<int N> struct Row {};
template<int A, int B> using First = Row<A>;
template<int A, int B> using First = Row<B>; // cf-fail
