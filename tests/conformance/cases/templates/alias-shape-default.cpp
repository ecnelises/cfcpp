/* cf-test
purpose = "A default alias of an earlier parameter preserves reference collapsing across a second default"
clauses = ["temp.alias", "temp.param", "temp.deduct.type", "dcl.ref"]
mode = "run"
result = 42
*/
template<class T> using Ref = T&&;
template<class T, class U = Ref<T>, class V = U&> using Get = V;
template<class T> int test(Get<T> r) { return ++r; }
int main(){int i=41; return test(i);}
