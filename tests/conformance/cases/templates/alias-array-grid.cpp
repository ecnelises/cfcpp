/* cf-test
purpose = "Remap both array bounds through a dependent alias before comparing redeclarations"
clauses = ["temp.alias", "temp.over.link", "dcl.array"]
mode = "run"
result = 42
*/
template<class T,int N> using Row = T[N];
template<class T,int N> using Grid = Row<T,N>[N+1];
template<class V,int M> using Grid = V[M+1][M];
static_assert(sizeof(Grid<char,6>) == 42);
int main(){ Grid<int,2> a{}; a[2][1]=42; return a[2][1]; }
