/* cf-test
purpose = "Use an alias template-id to inherit constructors in a non-template class."
clauses = ["namespace.udecl", "class.inhctor.init", "class.qual"]
mode = "run"
result = 42
*/
template<class T> struct B { int n; B(int x):n(x){} }; template<class T> using Alias=B<T>;
struct D : Alias<int> { using Alias<int>::Alias; };
int main(){return D(42).n;}
