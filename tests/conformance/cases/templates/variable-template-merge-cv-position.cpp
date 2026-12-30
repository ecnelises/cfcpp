/* cf-test
purpose = "The position of a top-level const qualifier does not affect equivalence."
clauses = ["temp.decls", "dcl.type.cv"]
mode = "run"
result = 42
*/
template<class T> extern T const v;
template<class U> const U v = 42;
int main() { return v<int>; }
