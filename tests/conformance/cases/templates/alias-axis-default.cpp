/* cf-test
purpose = "An inner alias argument supplies the deduced extent and a default supplies a dependent outer extent"
clauses = ["temp.alias", "temp.deduct.type", "temp.param", "dcl.array", "dcl.fct"]
mode = "run"
result = 42
*/
template<class T,int N> using Row=T[N];
template<class T,int N,int M=N+1> using Grid=Row<T,N>[M];
template<class T,int N> int read(Grid<T,N> &v) {return N+v[N][N-1];}
int main(){int a[3][2]{}; a[2][1]=40; return read(a);}
