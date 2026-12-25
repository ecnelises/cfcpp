/* cf-test
purpose = "Deduce the array extent and element through a reference to an alias specialization"
clauses = ["temp.alias", "temp.deduct.type", "temp.deduct.call", "dcl.array", "dcl.fct"]
mode = "run"
result = 42
*/
template<class T,int N> using Row=T[N];
template<class V,int M> int read(Row<V,M> &v) {return M+v[1];}
int main(){int values[3]={0,39}; return read(values);}
