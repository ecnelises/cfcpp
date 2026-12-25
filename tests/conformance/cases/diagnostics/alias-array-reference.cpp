/* cf-test
purpose = "A reference cannot be an array element type"
clauses = ["temp.alias", "dcl.array"]
mode = "diagnose"
code = "E.type.array"
*/
template<class T> using Row = T[3]; // cf-fail
using R = Row<int&>;
