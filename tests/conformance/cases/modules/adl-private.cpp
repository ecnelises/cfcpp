/* cf-test
purpose = "ADL cannot expose an ordinary non-exported namespace function"
clauses = ["basic.lookup.argdep","module.interface"]
mode = "diagnose"
units = ["units/entities.cppm"]
code = "E.lookup.name"
*/
import entities;
int main() { return internal(api::Item{42}); } // cf-fail
