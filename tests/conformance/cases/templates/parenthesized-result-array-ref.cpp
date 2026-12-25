/* cf-test
purpose = "Return an array reference whose function name and parameters are parenthesized."
clauses = ["dcl.meaning", "temp.decls", "dcl.fct"]
mode = "run"
result = 42
*/
int values[2] = {40,2};
template<class T> int (&row(T))[2] { return values; }
int main() { return row(0)[0] + row(1)[1]; }
