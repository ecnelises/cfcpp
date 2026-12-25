/* cf-test
purpose = "An invalid unused default must still discard the specialization after deducing an aliased array"
clauses = ["temp.alias", "temp.deduct.type", "dcl.array", "temp.spec.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.alias", "temp.deduct.type", "dcl.array", "temp.class.spec"]
*/
template<class T,int N> using Row=T[N];
template<class T,int N,class = Row<T, N-1>> using Checked = Row<T,N>;
template<class T> struct Code{static constexpr int n=0;};
template<class T,int N> struct Code<Checked<T,N>>{static constexpr int n=N;};
static_assert(Code<int[1]>::n==0);
int main(){return Code<int[42]>::n;}
