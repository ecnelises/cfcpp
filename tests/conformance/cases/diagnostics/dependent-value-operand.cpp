/* cf-test
purpose = "A redeclared alias whose constant operand changes denotes a different class specialization."
clauses = ["temp.arg.nontype", "temp.param", "temp.alias", "temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<int N> struct Row {};
template<int N> using Next = Row<N + 1>;
template<int M> using Next = Row<M + 2>; // cf-fail
