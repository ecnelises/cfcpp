/* cf-test
purpose = "A bound expression alone does not deduce its operand, but another parameter can supply it"
clauses = ["temp.alias", "temp.deduct.type", "dcl.array"]
mode = "run"
result = 42
*/
template<class T,int N> using Block=T[N+1];
template<int N> int check(Block<int,N>&) {return 0;}
int check(...){return 2;}
template<class T,int N> int length(Block<T,N>&, T (&)[N]) {return N*10;}
int main(){int a[5]={}, b[4]={}; return check(a)+length(a,b);}
