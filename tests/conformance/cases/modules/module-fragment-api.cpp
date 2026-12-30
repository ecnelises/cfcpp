/* cf-test
purpose = "Expose aliases, overloads, objects and templates from a global fragment through using-declarations."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.qual"]
units = ["units/module_fragment_api.cppm"]
mode = "run"
result = 42
*/
import module_fragment_api;
int main() {
  api::Box<api::Index> b{20};
  return api::eval(api::Key{api::get(b)}) + api::eval(19) + api::offset +
         int(api::Mode::one);
}
