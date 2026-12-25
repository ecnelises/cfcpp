/* cf-test
purpose = "An outer bound can remain unknown until an initializer determines it"
clauses = ["temp.alias", "dcl.array", "dcl.init.aggr"]
mode = "run"
result = 42
*/
template<class T,int N> using Rows = T[][N];
int main(){ Rows<int,2> x={{17,0},{0,25}}; static_assert(sizeof(x)==4*sizeof(int)); return x[0][0]+x[1][1]; }
