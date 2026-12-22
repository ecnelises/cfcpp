/* cf-test
purpose = "Global fragment helpers remain available to an exported template without propagating macros"
clauses = ["module.global.frag","module.reach","temp.dep"]
mode = "run"
result = 42
units = ["units/legacy.cppm"]
*/
import legacy_api;
#ifdef LEGACY_SCALE
#error A named module does not import macros.
#endif
int main() { return value(21); }
