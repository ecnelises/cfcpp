/* cf-test
purpose = "A const qualifier before a pointer array alias belongs to each pointer element during deduction"
clauses = ["temp.alias", "temp.deduct.type", "dcl.array", "basic.type.qualifier"]
mode = "run"
result = 42
*/
template<class T,int N> using Ptrs=T*[N];
template<class T,int N> int read(const Ptrs<T,N>& v) {return ++*v[N-1];}
int main(){int x=41; int* const a[1]={&x};return read(a);}
