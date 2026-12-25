/* cf-test
purpose = "A fixed outer bound makes an array reference alias overload more specialized"
clauses = ["temp.alias", "temp.deduct.partial", "temp.deduct.type", "dcl.array"]
mode = "run"
result = 42
*/
template<class T,int N> using Buffer=T[N];
template<class T,int N> int select(Buffer<T,N>& a){return N;}
template<class T> int select(Buffer<T,2>& a){return 40;}
int main(){int a[2]={}; int c[3]={}; return select(a)+select(c)-1;}
