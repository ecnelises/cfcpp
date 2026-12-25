/* cf-test
purpose = "Only the defining module unit runs an internal object's dynamic initialization."
clauses = ["module.import", "basic.link", "basic.start.dynamic"]
mode = "run"
result = 42
units = ["units/local_init.cppm"]
*/
import local_init;
int calls = 0;
extern "C" int tick() { return ++calls; }
int main() { return first() == 1 && calls == 1 ? 42 : 0; }
