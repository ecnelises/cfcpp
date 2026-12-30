/* cf-test
purpose = "Complete a requested instantiation from the later definition of its variable template."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> extern T v;
template int v<int>;
template<class T> T v = 42;
int main() { return v<int>; }
