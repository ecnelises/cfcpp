/* cf-test
purpose = "Keep an earlier default type argument when the definition renames the parameter."
clauses = ["temp.param"]
mode = "run"
result = 42
*/
template<class T = int> extern T v;
template<class U> U v = 42;
int main() { return v<>; }
