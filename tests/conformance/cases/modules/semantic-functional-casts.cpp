/* cf-test
purpose = "Preserve functional pointer casts separately from named static casts in an imported template."
clauses = ["module.import", "expr.type.conv", "expr.reinterpret.cast", "expr.static.cast"]
units = ["units/functional_casts.cppm"]
mode = "run"
result = 42
*/
import functional_casts;
int main() {
  int n = 40;
  auto bits = convert<unsigned long long>(&n);
  return *convert<int *>(bits) + checked<int>(2u);
}
