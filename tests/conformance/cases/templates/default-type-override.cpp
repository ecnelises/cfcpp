/* cf-test
purpose = "Supplying or deducing an argument prevents formation of an invalid default."
clauses = ["temp.param", "temp.arg", "temp.deduct", "temp.alias"]
mode = "run"
result = 42
*/
template<class T, class U = T &> using Select = U;
template<class T, class U = T &> int get(U value) { return value; }
int main() {
  Select<void, int> v = 42;
  return get<void>(v);
}
