/* cf-test
purpose = "Read the defined storage from a function parsed before the definition."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<class T> extern int v;
int read() { return v<int>; }
template<class U> int v = 42;
int main() { return read(); }
