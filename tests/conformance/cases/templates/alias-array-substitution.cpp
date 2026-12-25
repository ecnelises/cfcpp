/* cf-test
purpose = "Test invalid element types and non-positive array bounds in an immediate substitution context"
clauses = ["temp.alias", "temp.deduct", "dcl.array", "temp.spec.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.alias", "temp.deduct", "dcl.array", "temp.class.spec"]
*/
template<class T, int N> using Array = T[N];
template<class> using Void = void;
template<class T,int N,class=void> struct Select{static constexpr int n=0;};
template<class T,int N> struct Select<T,N,Void<Array<T,N>>>{static constexpr int n=42;};
static_assert(Select<int,0>::n==0 && Select<int,-2>::n==0);
static_assert(Select<void,1>::n==0 && Select<int&,1>::n==0);
int main(){return Select<int,2>::n;}
