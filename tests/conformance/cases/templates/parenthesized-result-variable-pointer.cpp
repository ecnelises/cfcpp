/* cf-test
purpose = "A variable template with a parenthesized pointer declarator can be called."
clauses = ["dcl.meaning", "temp.decls", "temp.names"]
mode = "run"
result = 42
*/
int f(int i){return 42+i;} template<class T> int (*p)(int)=f;
int main(){return p<int>(0);}
