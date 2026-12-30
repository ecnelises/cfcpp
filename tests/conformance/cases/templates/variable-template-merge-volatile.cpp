/* cf-test
purpose = "Reordered volatile qualification preserves the declaration."
clauses = ["temp.decls", "dcl.type.cv"]
mode = "run"
result = 42
*/
template<class T> extern volatile T v;
template<class U> U volatile v = 42;
int main() { return v<int>; }
