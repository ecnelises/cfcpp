/* cf-test
purpose = "Match the explicit function template-id inside the return declarator."
clauses = ["dcl.meaning", "temp.decls", "dcl.fct"]
mode = "run"
result = 42
*/
int x[3]={12,30,0}; template<unsigned N> int (&pick())[N];
template<> int (&pick<3>())[3]{return x;}
int main(){return pick<3>()[0]+pick<3>()[1];}
