/* cf-test
purpose = "Construct every element of the fixed bound array."
clauses = ["dcl.init"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
};
template<class T> constexpr X arr[2];
int main() { return arr<char>[1].n; }
