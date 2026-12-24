/* cf-test
purpose = "A namespace reflection requires constexpr storage"
clauses = ["expr.const.reflect"]
mode = "diagnose"
code = "E.reflect.storage"
years = [26]
*/
using I = decltype(^^::);
I x = ^^int; // cf-fail
