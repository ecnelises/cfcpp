/* cf-test
purpose = "Normalize leading and trailing results without changing the mapping of template parameters"
clauses = ["temp.over.link", "temp.deduct.decl"]
mode = "run"
result = 42
*/
template<class T> T id(T);
template<class U> auto id(U value) -> U { return value; }
int main() { return id(42); }
