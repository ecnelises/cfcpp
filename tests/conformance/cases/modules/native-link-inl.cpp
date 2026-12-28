/* cf-test
purpose = "Call one named module function through an imported inline definition and an ordinary definition."
clauses = ["module.unit", "basic.link", "module.import"]
units = ["units/native_link_inl.cppm"]
mode = "run"
result = 42
*/
import named.inl;
int main() { return plus(21) + from_api() - 22; }
