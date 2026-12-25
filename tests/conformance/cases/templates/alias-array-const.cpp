/* cf-test
purpose = "A const array of pointers has const elements and mutable pointees"
clauses = ["temp.alias", "dcl.array", "basic.type.qualifier"]
mode = "run"
result = 42
*/
template<class T> using Row = T*[2];
template<class T> using Links = const Row<T>;
template<class U> using Links = U *const[2];
int main() { int i=40; Links<int> a{&i, &i}; ++*a[0]; return ++*a[1]; }
