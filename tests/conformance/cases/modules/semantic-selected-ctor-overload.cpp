/* cf-test
purpose = "Resolve the recorded ordinary overload in a constexpr member initializer after restoring its declarations."
clauses = ["module.interface", "over.match", "class.base.init"]
units = ["units/semantic_selected_ctor_overload.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_ctor_overload;
int main() { return A(40).x; }
