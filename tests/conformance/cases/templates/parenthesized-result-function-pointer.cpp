/* cf-test
purpose = "Return a function pointer from a deduced function template."
clauses = ["dcl.meaning", "temp.decls", "dcl.fct"]
mode = "run"
result = 42
*/
int inc(int x){return x+1;}
template<class T> int (*operation(T))(int) {return inc;}
int main(){return operation(0)(41);}
