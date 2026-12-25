/* cf-test
purpose = "A parenthesized variable template-id binds a reference to an array."
clauses = ["dcl.meaning", "temp.decls", "temp.names"]
mode = "run"
result = 42
*/
int x[2]={40,2}; template<class T> int (&alias)[2]=x;
int main(){return alias<int>[0]+alias<long>[1];}
