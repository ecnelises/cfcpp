/* cf-test
purpose = "A leading return type sees the template parameter before the qualified declarator enters the class scope."
clauses = ["temp.local", "temp.mem", "dcl.meaning"]
mode = "run"
result = 42
*/
struct Data { int n; };
struct Base { using U = char; };
template<class T> struct D : Base { T build(); };
template<class U> U D<U>::build() { return Data{42}; }
int main() { D<Data> item; return item.build().n; }
