/* cf-test
purpose = "A substituted array bound must be positive"
clauses = ["temp.alias", "dcl.array"]
mode = "diagnose"
code = "E.type.array"
*/
template<class T,int N> using Block = T[N-1]; // cf-fail
Block<int,1> data;
