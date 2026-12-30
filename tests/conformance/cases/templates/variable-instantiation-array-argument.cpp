/* cf-test
purpose = "Allow an array type argument to supply the outer bound."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> T v = {};
template int v<int[16]>[];
int main() {
  v<int[16]>[15] = 42;
  return v<int[16]>[15];
}
