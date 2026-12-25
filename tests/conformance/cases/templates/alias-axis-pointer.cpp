/* cf-test
purpose = "Peel a pointer to an array alias before deducing the element pointer and bound"
clauses = ["temp.alias", "temp.deduct.type", "dcl.array"]
mode = "run"
result = 42
*/
template<class T,int N> using Block=T*[N];
template<class V,int M> int read(Block<V,M>* v){return M+*(*v)[0];}
int main(){int x=40; int *a[2]={&x}; return read(&a);}
