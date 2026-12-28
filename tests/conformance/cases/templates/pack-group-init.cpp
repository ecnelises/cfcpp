/* cf-test
purpose = "Expand a shift in the elements of a braced initializer."
clauses = ["temp.variadic", "temp.names"]
mode = "run"
result = 42
*/
template<int... Ns> int test() {
  int values[] = {40, (Ns >> 3)...};
  return values[0] + values[1] + values[2] + values[3];
}
int main() { return test<2, 3, 19>(); }
