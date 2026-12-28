/* cf-test
purpose = "Remove a comparison expansion with an empty pack while retaining a fixed argument."
clauses = ["temp.variadic", "temp.names"]
mode = "run"
result = 42
*/
template<int... Ns> int visit() { return (Ns + ... + 0); }
template<int... Ns> int test() {
  int result[] = {visit<42, (Ns < 10)...>()};
  return result[0];
}
int main() { return test<>(); }
