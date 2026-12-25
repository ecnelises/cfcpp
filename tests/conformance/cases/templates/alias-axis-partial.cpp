/* cf-test
purpose = "A partial specialization deduces the inner extent and checks the substituted outer dimension"
clauses = ["temp.alias", "temp.deduct.type", "dcl.array", "temp.spec.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.alias", "temp.deduct.type", "dcl.array", "temp.class.spec"]
*/
template<class T,int N> using Row=T[N];
template<class T,int N> using Grid=Row<T,N>[N+1];
template<class T> struct Code{static constexpr int n=0;};
template<class T,int N> struct Code<Grid<T,N>>{static constexpr int n=N;};
static_assert(Code<int[3][3]>::n==0);
int main(){return Code<int[43][42]>::n;}
