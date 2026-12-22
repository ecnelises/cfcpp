/* cf-test
purpose = "Imports must precede other declarations in module purview"
clauses = ["module.import"]
mode = "diagnose"
units = ["units/entities.cppm"]
code = "E.module.order"
*/
export module late;
int x;
import entities; // cf-fail
