/* cf-test
purpose = "Exported imports propagate namespace variables, functions and class definitions"
clauses = ["module.import","module.interface"]
mode = "run"
result = 42
units = ["units/entities.cppm","units/forward.cppm"]
*/
import forward;
int main() { return twice(api::Item{api::delta}); }
