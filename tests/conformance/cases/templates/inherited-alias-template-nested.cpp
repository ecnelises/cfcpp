/* cf-test
purpose = "A dependent alias with nested template arguments retains the identifier used to inherit constructors."
clauses = ["namespace.udecl", "class.inhctor.init", "class.qual"]
mode = "run"
result = 42
*/
template<class T> struct B { int n; B(int x):n(x){} }; template<class T> struct S {template<class U> using Alias=B<U>;};
template<class T> struct D : S<int>::Alias<B<T>> { using S<int>::Alias<B<T>>::Alias; };
int main(){return D<int>(42).n;}
