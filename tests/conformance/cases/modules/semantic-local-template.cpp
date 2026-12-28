/* cf-test
purpose = "Bind a template template parameter in the local parameter list of an imported requires-expression."
clauses = ["expr.prim.req", "module.import", "temp.constr"]
units = ["units/semantic_local_template.cppm"]
mode = "run"
result = 42
*/
import semantic_local_template;
template<class T> struct Value { T value; };
template<class T> struct Other { T missing; };
static_assert(HasValue<Value, int> && !HasValue<Other, int>);
int main() { return 42; }
