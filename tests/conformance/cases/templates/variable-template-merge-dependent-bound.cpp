/* cf-test
purpose = "Rebind the array bound through corresponding constant parameters."
clauses = ["dcl.array", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<int N> extern int v[N];
template<int M> int v[M] = {20, 22};
int main() { return v<2>[0] + v<2>[1]; }
