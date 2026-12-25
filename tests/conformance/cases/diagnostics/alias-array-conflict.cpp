/* cf-test
purpose = "Inverting dependent array dimensions changes the aliased type"
clauses = ["temp.alias", "temp.over.link", "dcl.array"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T,int N> using Row = T[N];
template<class T,int N> using Grid = Row<T,N>[N+1];
template<class T,int N> using Grid = T[N][N+1]; // cf-fail
