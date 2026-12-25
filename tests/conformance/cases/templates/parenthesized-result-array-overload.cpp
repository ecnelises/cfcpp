/* cf-test
purpose = "Match the pointer overload against a fallback returning a reference to an array in an unevaluated operand."
clauses = ["dcl.meaning", "temp.decls", "dcl.fct"]
mode = "run"
result = 42
*/
template<class T> char (&probe(void*))[2];
template<class T> char probe(T*);
template<class T> constexpr bool matched = 1 == sizeof(probe<T>(static_cast<T*>(nullptr)));
static_assert(matched<int>);
int main(){return 42;}
