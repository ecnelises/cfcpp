/* cf-test
purpose = "A by-value array alias parameter loses its first bound before deduction"
clauses = ["temp.alias", "temp.deduct.call", "temp.deduct.type", "dcl.fct"]
mode = "run"
result = 42
*/
template<class T, int N> using Grid = T[7][N];
template<class T, int N> int size(Grid<T,N> a){return N + a[1][N-1];}
int main(){int a[2][2]{}; a[1][1]=40; return size(a);}
