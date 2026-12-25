/* cf-test
purpose = "Substitute a dependent bound after a parenthesized function declarator."
clauses = ["dcl.meaning", "temp.decls", "dcl.fct"]
mode = "run"
result = 42
*/
template<class T> int (&p(T))[sizeof(T)];
static_assert(sizeof(p('c'))==sizeof(int));
int main(){return 42;}
