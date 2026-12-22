/* cf-test
purpose = "ADL does not expose a non-exported namespace function template"
clauses = ["basic.lookup.argdep","module.interface"]
mode = "diagnose"
units = ["units/entities.cppm"]
code = "E.lookup.name"
*/
import entities;
int main() { return hidden(api::Item{42}); } // cf-fail
