/* cf-test
purpose = "A forward declaration of an imported class template does not supply a definition for sizeof."
clauses = ["module.interface", "module.import", "temp.inst"]
units = ["units/semantic_forward_class.cppm"]
mode = "diagnose"
code = "E.sema"
*/
import semantic_forward_class;
int main() { return sizeof(Cell<int>); } // cf-fail
