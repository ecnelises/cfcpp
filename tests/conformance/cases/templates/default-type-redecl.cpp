/* cf-test
purpose = "An explicit class argument matching a default keeps an alias redeclaration equivalent."
clauses = ["temp.param", "temp.arg", "temp.alias"]
mode = "run"
result = 42
*/
template<class A, class B = A *> struct Holder { B b; };
template<class T> using View = Holder<T>;
template<class U> using View = Holder<U, U *>;
int main() { int n = 42; return *View<int>{&n}.b; }
