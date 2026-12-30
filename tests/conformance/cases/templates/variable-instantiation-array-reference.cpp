/* cf-test
purpose = "A template-id in a reference declarator may precede an array suffix."
clauses = ["temp.explicit", "dcl.ref"]
mode = "run"
result = 42
*/
int a[2] = {40, 2};
template<class T> T (&v)[2] = a;
template int (&v<int>)[2];
int main() { return v<int>[0] + v<int>[1]; }
