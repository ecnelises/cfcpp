/* cf-test
purpose = "Diagnose narrowing to the substituted type of an imported constant parameter."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_value_invalid.cppm"]
mode = "diagnose"
code = "E.init.narrowing"
*/
import semantic_value_invalid;
Count<unsigned char, 300> invalid; // cf-fail
