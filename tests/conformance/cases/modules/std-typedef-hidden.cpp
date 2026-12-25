/* cf-test
purpose = "The standard module does not export global C compatibility typedefs"
clauses = ["headers", "std.modules", "module.import"]
mode = "diagnose"
code = "E.lookup.type"
years = [23,26]
reference_requires = {__cpp_lib_modules = 202207}
*/
import std;
std::uint32_t x;
::uint32_t y; // cf-fail
