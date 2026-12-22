/* cf-test
purpose = "The first declaration of a class determines whether its name is exported"
clauses = ["module.interface"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
export module output;
struct Item;
export struct Item {}; // cf-fail
