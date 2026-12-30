/* cf-test
purpose = "Instantiate an inline variable without repeating inline."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> inline T v = 42;
template int v<int>;
int main() { return v<int>; }
