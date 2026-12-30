/* cf-test
purpose = "Array bounds attach to the grouped declarator-id."
clauses = ["dcl.ambig.res", "dcl.array"]
mode = "run"
result = 42
*/
template<class T> T(arr)[2] = {20, 22};
int main() { return arr<int>[0] + arr<int>[1]; }
