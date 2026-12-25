/* cf-test
purpose = "Inherit constructors through the written identifier of a base alias template."
clauses = ["namespace.udecl", "class.inhctor.init", "class.qual"]
mode = "run"
result = 42
*/
template<class T> struct B { int n; B(int x):n(x){} }; template<class T> using Alias=B<T>;
template<class T> struct D : Alias<T> { using Alias<T>::Alias; };
int main(){return D<int>(42).n;}
