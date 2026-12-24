/* cf-test
purpose = "A runtime function cannot take a reflection"
clauses = ["expr.const.reflect"]
mode = "diagnose"
code = "E.reflect.function"
years = [26]
*/
using I = decltype(^^::);
void f(I); // cf-fail
