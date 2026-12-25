/* cf-test
purpose = "Reference collapsing applies after selecting an alias default, before deduction"
clauses = ["temp.alias", "temp.deduct.type", "dcl.ref"]
mode = "run"
result = 42
*/
template<class T, class U = T&> using First = U;
template<class T> using Ref = First<T&&>;
template<class T> constexpr int test(Ref<T> t) { return ++t; }
int main(){int x = 41; return test(x);}
