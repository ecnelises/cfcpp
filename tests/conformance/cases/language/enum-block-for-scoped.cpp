/* cf-test
purpose = "Use a scoped enum object in a classic for initializer."
clauses = ["stmt.pre", "stmt.for"]
mode = "run"
result = 42
*/
int main() {
  for (enum class E : unsigned{v = 42} i = E::v;;)
    return int(i);
}
