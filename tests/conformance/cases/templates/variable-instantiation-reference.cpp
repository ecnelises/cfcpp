/* cf-test
purpose = "Preserve a reference specialization's referent."
clauses = ["temp.explicit", "dcl.ref"]
mode = "run"
result = 42
*/
int n = 42;
template<class T> T &v = n;
template int &v<int>;
int main() { return v<int>; }
