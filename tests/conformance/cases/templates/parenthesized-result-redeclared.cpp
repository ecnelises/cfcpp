/* cf-test
purpose = "A definition can rename the parameters of a previous array reference return declaration."
clauses = ["dcl.meaning", "temp.decls", "dcl.fct"]
mode = "run"
result = 42
*/
int x[2]={40,2}; template<class T> int (&fetch(T))[2]; template<class U> int (&fetch(U))[2]{return x;}
int main(){return fetch(0)[0]+fetch(0)[1];}
