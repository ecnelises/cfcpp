/* cf-test
purpose = "Deduce the extents of a reference produced by a nested alias template"
clauses = ["temp.alias", "temp.deduct.type", "dcl.array", "dcl.ref"]
mode = "run"
result = 42
*/
template<class T,int M,int N> using Matrix=T[M][N];
template<class X,int A,int B> using Ref=Matrix<X,B,A>&;
template<class T,int A,int B> int read(Ref<T,A,B> a){return A*10+B;}
int main(){int m[2][4]{};return read(m);}
